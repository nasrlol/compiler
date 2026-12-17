internal b32 is_nil_ast_node(AstNode *node)
{
	return (node == NULL || node == &nil_ast_node);
}

// used to fill in the AstNode (new_node)
// TokenNode *token_node is the current node in the iteration over the
// token stream produced by the lexer

internal void handle_binary_expression(TokenNode *token_node, AstNode *new_node, Ast *ast)
{
	new_node->type             = AstNodeType::Binary;
	AstNode *current_ast_node = ast->current;
	ast->current->first        = current_ast_node;
	// TODO: ...
	
}

internal void handle_ternary_expression()
{
	/// TODO: do we have any ternary expressions in the language?
}

internal void adopt_ast_node(Ast *ast, AstNode *node)
{
	node->parent       = ast->current;
	ast->current->next = node;
}

// TODO: do we want a reference or copy of the token we are working on?
internal Ast *parse_tokenized_tree(Arena *arena, TokenList *list)
{
	assert_true(list);
	Ast      *ast = push_struct(arena, Ast);
	MemStack *stack;
	stack = arena_to_stack(arena, MiB(10));
	
	for(TokenNode *token_node = list->current; !is_nil_token_node(token_node); token_node = token_node->next) {
		
		AstNode *new_node = stack_push_struct(stack, AstNode);
		
		// TODO: cleanup after scan
		if(!new_node) {
			// NOTE: this doesn't need to be part of the compiler output because it should never fail
			log_info("Failed to push AST node onto the stack");
			return NULL;
		}
		
		fill_ast_node_field_with_nil_node(new_node, first);
		fill_ast_node_field_with_nil_node(new_node, last);
		fill_ast_node_field_with_nil_node(new_node, parent);
		fill_ast_node_field_with_nil_node(new_node, next);
		
		switch (token_node->token->type) {
			case TokenType::TokenType_Identifier: {
				if(is_nil_ast_node(ast->current)) {
					ast->current       = new_node;
					ast->current->type = AstNodeType::IdentExpr;
				}
			} break;
			
			case TokenType::TokenType_Keyword: {
				if(is_nil_ast_node(ast->current->first) &&
				   ast->current->type == AstNodeType::Literal) {
					new_node->type = AstNodeType::Assignment;
					ast->current   = new_node;
				}
			} break;
			
			// TODO: or do we mark this as an expression and evaluate it later?
			// this can be taken as a value or parameter
			case TokenType::TokenType_Number: {
				if(ast->current->type == AstNodeType::Function ||
				   ast->current->type == AstNodeType::IdentExpr) {
				}
			} break;
			
			case TokenType::TokenType_Double_Equal: {
				handle_binary_expression(token_node, new_node, ast);
			} break;
			
			case TokenType::TokenType_Greater_Equal: {
			} break;
			
			case TokenType::TokenType_Lesser_Equal: {
			} break;
#if 0
			
			case TokenType::TokenType_Param: {
				if(node->first->token->type != (enum TokenType)'{') {
					log_info("Error: '}' does not match an opening '{'");
				} else {
					Token *brace_token  = push_struct(arena, Token);
					tree->current->last = node;
					brace_token->type         = TokenType::Param;
					brace_token->line         = tree->nl_count;
					brace_token->as_str = str8("}");
					
					if(is_nil_token_node(tree->current->last)) {
						node->token    = brace_token;
						node->flag     = TokenNodeFlags::Child;
						node->previous = tree->current;
						node->parent   = node->previous->parent;
						
						fill_token_node_field_with_nil_node(last);
						fill_token_node_field_with_nil_node(first);
						fill_token_node_field_with_nil_node(child); fill_token_node_field_with_nil_node(next); } else { TokenNode *next_node = tree->current->last->next;
						next_node->token     = brace_token;
						next_node->flag      = TokenNodeFlags::Invalid;
						next_node->previous  = tree->current->last;
						next_node->parent    = tree->current->last->parent;
					}
				}
				
				
			} break;
			
			case TokenType::TokenType_Right_Shift: {
			} break;
			
			case TokenType::TokenType_Left_Shift: {
			} break;
			
			case TokenType::TokenType_Asterisk: {
			} break;
			
#endif
			
			default: {
				
			} break;
		}
	}
	
	return NULL;
}
