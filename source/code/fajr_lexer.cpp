internal b32 is_nil_token_node(TokenNode *node)
{
	
	return node == NULL || node == &nil_token_node;
}

internal void lexer_debug_str8_diff(TokenList *list, Arena *arena, u64 diff_size,
									const char *function_name, String8 buffer)
{
    ScratchArena scratch = scratch_start(arena);
    String8 debug_log = push_string8(arena, diff_size);
    unused(debug_log);
    mem_cpy(&debug_log, &buffer, buffer.size);
    debug_log.size = diff_size;
    print("call: {} \t{}", function_name, debug_log);
    scratch_end(&scratch);
}
#if 0
// create tokens, from a certain starting position until a certain
// delimiter. build the tokens and push them onto the list
internal void lexer_push_token_children(Arena *arena, String8 buffer, TokenList *list, String8List *delimiters)
{
    String8 buffer_copy = push_string8(arena, buffer.size);
    mem_cpy(&buffer_copy, &buffer, buffer.size);
	
    for_str8_node(delimiters, delimiter_node) {
        for_str8_match(buffer_copy, delimiter_node->value) {
            TokenNode *child_node    = push_struct(arena, TokenNode);
            TokenNode *current_node = list->current;
			
            if(!is_nil_token_node(current_node->first)) {
                current_node->first = child_node;
                current_node->last  = child_node;
            } else {
                child_node->previous      = current_node->last;
                child_node->parent        = current_node->parent;
                current_node->last->next = child_node;
                current_node->last       = child_node;
            }
        }
    }
}
#endif

internal void lexer_push_token_node_token_list(TokenList *list, TokenNode *node)
{
    fill_token_node_field_with_nil_node(next);
	node->previous              = list->last;
	
    if(is_nil_token_node(list->first) || is_nil_token_node(list->last))
	{
        list->first             = node;
    }
	else
	{
		list->last->next        = node;
	}
	
	list->last                  = node;
	list->current               = node;
	list->size                  += 1;
}


internal b32 lexer_character_is_delimiter(u8 character)
{
	return character == '(' || character == ')' || character == '[' || character == ']' || character == '{' || character == '}' || character == '|' || character == ',' || character == '!' || character == '<' || character == '=' || character == '>' || character == '-' || character == '+' || character == '%' || character == '&' || character == '*' || character == '/' || character == ';';
}

internal String8 lexer_parse_expression(Arena *arena, String8 buffer)
{
	if(buffer.size == 0) return str8_zero();
	u8 current_character = buffer.data[0];
	
	if(current_character == '"')
	{
		u64 close_delimiter_index = 1;
		while(close_delimiter_index < buffer.size && buffer.data[close_delimiter_index] != '"')
		{
			// TODO: how do you handle an escape character
			close_delimiter_index += 1;
		}
        assert_log(close_delimiter_index < buffer.size, "Error: unterminated string");
		return str8_create_substr(&buffer, 0, close_delimiter_index + 1);
		
	}
	
	if(lexer_character_is_delimiter(current_character))
	{
		return String8{buffer.data, 1};
	}
	
	if(cstring_is_alpha(current_character) || cstring_is_digit(current_character))
	{
		u64 length = 0;
		while(length < buffer.size &&
			  (cstring_is_alpha(buffer.data[length]) ||
			   cstring_is_digit(buffer.data[length]) ||
			   buffer.data[length] == '_')) {
			length += 1;
		}
		return str8_create_substr(&buffer, 0, length);
	}
	
	return String8{};
}


internal Keyword lexer_lexeme_is_keyword(String8 lexeme)
{
	for(u64 index = Keyword_None + 1; index < array_count(reserved_words); ++index)
	{
		if(str8_is_match(lexeme, reserved_words[index]))
		{
			return (Keyword)index;
		}
	}
	return Keyword_None;
}

internal TokenList *lexer_tokenize(Arena *arena, String8 buffer);
internal void mt_lexer_tokenize(void *raw)
{
	LexArg *arg  = (LexArg *)raw;
	arg->result = lexer_tokenize(arg->arena.arena, arg->buffer);
}

internal TokenList *lexer_tokenize(Arena *arena, String8 buffer)
{
	d_assert(buffer.size);
	d_assert(!str8_is_empty(&buffer));
	
	TokenList *list = push_struct_zero(arena, TokenList);
	u64 new_lines = 1;
	String8 local_buffer = push_string8(arena, buffer.size);
	str8_copy(&local_buffer, &buffer);
	u64 index = 0;
	
	while(local_buffer.size != 0)
	{
		u8 current_character = local_buffer.data[0];
		
		b32 is_newline       = cstring_is_newline(current_character);
		b32 is_whitespace    = cstring_is_whitespace(current_character);
		
		if(is_newline || is_whitespace)
		{
			if(is_newline)
			{
				new_lines += 1;
			}
			local_buffer = str8_chop_left(local_buffer, 1);
			continue;
		}
		
		String8 lexeme = lexer_parse_expression(arena, local_buffer);
		
		//- make token node
		{
			TokenNode *node = push_struct_zero(arena, TokenNode);
			node->token = push_struct_zero(arena, Token);
			
			// make token
			{
				Keyword k = lexer_lexeme_is_keyword(lexeme);
				// NOTE: Fixed,  eventhough its not a keyword its always an identifier of some sort
				{
					node->token->keyword       = k;
					node->token->value         = lexeme;
					node->buffer_index         = index; // TODO: there is a bug with this one and it should be more like position relative to the new line
					node->token->line          = new_lines;
					lexer_push_token_node_token_list(list, node);
				}
			}
		}
		
		u64 chop_size = 0;
		
		if(lexeme.size == 0)
		{
			chop_size = 1;
		}
		else
		{
			chop_size = lexeme.size;
		}
		
		local_buffer = str8_chop_left(local_buffer, chop_size);
		index        += 1;
		
	}
	
	return list;
}