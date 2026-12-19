#include "base/base_include.h"

#include "fajr_lexer.h"
#include "fajr_parser.h"

#include "fajr.h"
#include "fajr_messages.h"
#include "fajr_parse_table.h"
#include "fajr_lexer.cpp"
#include "fajr_parser.cpp"

template <typename T>
internal T *peek_forward_rec(T *node, s32 steps) {
    if(steps > 0) return peek_forward_rec(node->next, steps - 1);
    return node;
}

//- Modules
internal b32 is_nil_module(Module *module) {
    return (module == NULL || module == &nil_module);
}


internal Module *make_module(Arena *arena, String8 name, Module *owner)
{
	Module *new_module = push_struct_zero(arena, Module);
	new_module->next   = &nil_module;
	new_module->prev   = &nil_module;
	new_module->owner  = owner;
	
	if(is_nil_module(owner))
	{
		new_module->owner = &nil_module;
	}
	else if(owner->file_name.size != 0)
	{
		str8_copy(&new_module->owner->file_name, &owner->file_name);
	}
	
	if(owner->file_name.size != 0) str8_copy(&new_module->owner->file_name, &owner->file_name);
	if(name.size != 0) str8_copy(&new_module->file_name, &name);
	
	return new_module;
}

internal void modules_push_new(ModuleList *modules, Module *module)
{
    module->next = &nil_module;
    module->prev = &nil_module;
	
    if(is_nil_module(modules->root))
    {
		modules->root = module;
    }
    else
    {
		module->prev           = modules->current;
		modules->current->next = module;
    }
	
    modules->current = module;
    modules->count++;
}

//-

internal b32 detect_import_cycle_in_modules(ModuleList *modules) {
    for(Module *fast = modules->current; !is_nil_module(fast) && !is_nil_module(fast->next) ; fast = peek_forward_rec(fast, 1))
    {
		for(Module *slow = modules->current; !is_nil_module(slow) && is_nil_module(slow->next->next); slow = peek_forward_rec(slow, 2))
		{
			return false;
		}
    }
    return false;
}

internal String8 consume_param(Arena *arena, String8 argument, String8 delimiter)
{
	u64 position = 0;
	if(!str8_find(&argument, 0, delimiter, &position)) return str8_zero();
	
    return str8_chop_left(argument, position + delimiter.size);
}

internal b32 proc_table_contains_entrypoint(TokenList *list)
{
	
    for_token_node(node, list, &nil_token_node)
    {
		if(str8_is_match(node->token->value, str8("main")))
		{
			return true;
		}
    }
    return false;
}

//- Handle directives
// NOTE: we return a list a of all keyword sign values that we found within the current bufferr
// when find any 1..n we return the next tokens in a String8List.

internal String8List *handle_directives(Arena *arena, String8 buffer, String8 directive_marker, String8 directive_keyword)
{
    assert_log(buffer.size, "the buffer was empty");
    String8List *directive_values = push_struct_zero(arena, String8List);
	
	
    b32 found_marker = false;
    u64 marker_offset = 0;
    found_marker = str8_find(&buffer, 0, directive_marker, &marker_offset);
	
    while(found_marker)
    {
		// TODO: think about how we delete the keywords because they should get handled here
		buffer = str8_chop_left(buffer, marker_offset + 1);
		
		String8 directive_word = {};
		u64 import_offset = 0;
		
		//- get word with single delimiter
		{
			String8 word_delimiter = str8(" ");
			u64 word_length        = 0;
			b32 reached_delimiter  = false;
			
			ScratchArena scratch   = scratch_start(arena);
			String8 word_cursor    = push_string8(scratch.arena, buffer.size);
			str8_copy(&word_cursor, &buffer);
			for(u32 char_index = 0; (!reached_delimiter) && (char_index < word_cursor.size); ++char_index, word_length = char_index)
			{
				word_cursor.data += 1;
				reached_delimiter = str8_is_any_match(word_cursor, word_delimiter);
			}
			scratch_end(&scratch);
			
			d_assert(word_length != 0);
			
			String8 word   = push_string8(arena, word_length);
			word           = str8_create_substr(&buffer, 0, word_length);
			directive_word = word;
			import_offset += word_length;
		}
		
		
		
		if(str8_is_match(directive_word, directive_keyword))
		{
			String8 directive_value = {};
			
			//- get value with multiple delimiters
			{
				u64 value_length = 0;
				b32 reached_delimiter = false;
				ScratchArena scratch = scratch_start(arena);
				String8List *value_delimiters = push_struct_zero(scratch.arena, String8List);
				
				// push regular delimiters, maybe i should make this a str8 function that checks for all the defualt eol delimters, or word seperator?
				// maybe including parans etc.. call that the get word function. it goes until the first delimiter. but the issue with that function is that its too generic
				{
					String8Node *space_node = push_struct(scratch.arena, String8Node); *space_node = str8_node(" ");
					String8Node *newline_node    = push_struct(scratch.arena, String8Node); *newline_node    = str8_node("\n");
					str8_list_push_node(value_delimiters, space_node);
					str8_list_push_node(value_delimiters, newline_node);
				}
				
				
				String8 value_cursor = push_string8(scratch.arena, buffer.size);
				str8_copy(&value_cursor, &buffer);
				
				for(u32 char_index = 0; (!reached_delimiter) && (char_index < value_cursor.size); ++char_index, value_length = char_index)
				{
					value_cursor.data += 1;
					for_str8_node(value_delimiters, delimiter_node)
					{
						reached_delimiter = str8_is_any_match(value_cursor, delimiter_node->value);
						if(reached_delimiter)
						{
							break;
						}
					}
				}
				
				scratch_end(&scratch);
				
				d_assert(value_length != 0);
				String8 substring = push_string8(arena, value_length);
				substring = str8_create_substr(&buffer, import_offset + 1, value_length);
				directive_value = substring;
				
			}
			
			while(cstring_is_whitespace(*buffer.data)) { buffer = str8_chop_left(buffer, 1); }
			String8Node *directive_value_node = push_struct(arena, String8Node);
			*directive_value_node = to_string8_node(directive_value);
			d_assert(str8_list_push_node(directive_values, directive_value_node));
		}
		else if(str8_is_empty(&directive_word))
		{
			print("Error: {}", directive_word);
			assert_log(0, "Pound sign was found but no directive defined.");
		}
		found_marker = str8_find(&buffer, 0, directive_marker, &marker_offset);
		
    }
	
    return directive_values;
}

// dumb wrapper
internal b32 handle_imports(Arena *arena, String8 buffer, String8List *out)
{
    String8 directive_marker = str8("#");
    String8 directive_keyword = str8("import");
	String8List *result = handle_directives(arena, buffer,  directive_marker, directive_keyword);
	if(result->count != 0)
	{
		return false;
	}
	
	out = result;
	return true;
}

//-

// TODO: ...
internal String8
metaprogram(String8 buffer) { return buffer; }

internal String8 build_path(Arena *arena, String8 source_dir, String8 name, b32 relative)
{
    String8 result = push_string8(arena, source_dir.size + name.size);
    result.size = 0;
	
    if(relative) {
		source_dir = str8("./");
		if(str8_starts_with(name, str8("./")))
		{
			name = str8_chop_left(name, 2);
		}
    }
	
    result = str8_insert(arena, source_dir, name, source_dir.size);
    source_dir = str8_concat(arena, source_dir, str8("/"));
    return result;
}

internal String8 strip_file_name_from_path(Arena *arena, String8 path)
{
    String8 result = push_string8(arena, path.size);
    result.size = 0;
    for(u64 index = path.size; index > 0; --index)
    {
		if(cstring_is_slash(path.data[index - 1]))
		{
			u64 slash_index = index;
			result = str8_chop_right(path, path.size - (slash_index ? slash_index : 1));
			break;
		}
    }
	
    return result;
}

internal void help()
{
	print("No parameters passed. The compiler will search for the entry point "
		  "and use it as the compilation target.\n"
		  "\n"
		  "Usage:\n"
		  "  help [--source=<file>] [--include=<directory>] [--output=<file>]\n"
		  "\n"
		  "Options:\n"
		  "  --source=<file>          Specify the source file (e.g. example.jr).\n"
		  "  --include=<directory>    Include a directory and recursively compile its source files.\n"
		  "  --output=<file>          Specify the output executable (e.g. example.exe).\n"
		  );
}

internal String8 get_directory_from_path(String8 path)
{
	u64 slash = 0;
	if(!str8_find_last(&path, str8("/"), &slash)) return str8_zero();
	return str8_chop_right(path, path.size - (slash + 1));
}

internal Module *handle_module_if_possible(Arena *arena, String8 source_path)
{
	// NOTE: handle the target module, when not doing a directory scan this is usefull because we chase imports and the first import we handle is the target.
	// and after wards we get the rest
	if(source_path.size == 0) return &nil_module;
	
	Module *module         = push_struct_zero(arena, Module);
	
	module->directory      = get_directory_from_path(source_path);
#if 0
	module->file_name      = str8_chop_left(source_path, module->directory.size);
#endif
	module->file_name      = source_path;
	
	module->owner          = &nil_module;
	return module;
	
}

internal b32 module_list_contains(ModuleList *modules, String8 file_name)
{
    for(Module *m = modules->root; !is_nil_module(m); m = m->next)
        if(str8_is_match(m->file_name, file_name)) return true;
    return false;
}

int main(int argc, char **argv)
{
    Arena *arena = arena_create(MiB(64));
    assert_log(arena, "Failed to allocate memory");
	
    install_signal_handlers;
	
    String8     source_path          = {};
    ModuleList  *modules             = push_struct(arena, ModuleList);
    ModuleList  *module_list         = push_struct(arena, ModuleList);
	
	
    if(argc <= 1)
    {
		help();
		return 0;
    }
    else
    {
        for(u64 index = 1; index < (u64)argc; ++index)
		{
			String8 argument = str8(argv[index]);
			
			if(str8_starts_with(argument, str8("--")))
			{
				if(str8_starts_with(argument, str8("--include")) || str8_starts_with(argument, str8("-i")))
				{
					// get the next argument
					// TODO: i forgot why i had put 9 here
					if(++index < 9) argument = str8(argv[++index]);
					else
					{
						print("no file passed to {}!", argument);
						help();
						return 1;
					}
					// using the str8 function here because i dont know the env could return somehting weird or something
					if(!str8_is_empty(&argument))
					{
						Module *module = make_module(arena, argument, &nil_module);
						modules_push_new(modules, module);
					}
				}
				else if(str8_starts_with(argument, str8("--source")))
				{
					source_path = consume_param(arena, argument, str8("="));
				}
				else if(str8_starts_with(argument, str8("--output")) || str8_starts_with(argument, str8("-o")))
				{
					// TODO: handle output file
					
				}
			}
			else if(str8_is_match(str8_get_file_extension(argument), str8("jr")))
			{
				source_path = argument;
				d_assert(source_path.size != 0);
#if 0 // pretty sure we dont care about this because we handle this later
				Module *module = make_module(arena, argument, str8_zero());
				modules_push_new(modules, module);
#endif
			}
			else
			{
				
				print("okay we are smart");
				source_path = consume_param(arena, argument, str8("="));
				if(source_path.size == 0 || !file_exists(arena, source_path))
				{
					print("{} not recognized", argument);
					help();
					return 1;
				}
			}
			
        }
    }
	
	//- handle target module
	{
		Module *module = handle_module_if_possible(arena, source_path);
		if(module != &nil_module)
		{
			modules_push_new(modules, module);
			modules->target_module = module;
		}
	}
	
    
#if 0
	String8 dir = strip_file_name_from_path(arena, get_current_directory(arena));
#endif
	String8 dir = get_current_directory(arena);
	
	// handle target module first before the rest
	{
		String8 path = build_path(arena, dir, modules->target_module->file_name, false);
		modules->target_module->buffer = file_load(arena, path);
	}
	
	String8List *imported_file_names = push_struct_zero(arena, String8List);
	
	for(Module *module = modules->root; !is_nil_module(module); module = module->next)
	{
		String8 path   = build_path(arena, dir, module->file_name, false);
		module->buffer = file_load(arena, path);
		
		module->buffer = str8_cut_match(arena, module->buffer, str8("//"), str8("\n"));
		module->buffer = str8_cut_match(arena, module->buffer, str8("/*"), str8("*/"));
		
		String8List *imports = push_struct_zero(arena, String8List);
		b32 found_imports = handle_imports(arena, module->buffer, imports);
		if(found_imports)
		{
			for_str8_node(imports, import)
			{
				if(module_list_contains(modules, import->value)) continue;
				Module *new_module     = push_struct_zero(arena, Module);
				new_module->file_name  = import->value;
				new_module->owner = module;
				modules_push_new(modules, new_module);
			}
		}
	}
	
	//-
	
	u64    count           = modules->count;
	Thread *module_threads = push_array_zero(arena, Thread, count);
	
	
	
	
	{ //- lexer
		LexArg *args           = push_array_zero(arena, LexArg, count);
		u64 thread_idx = 0;
		
		for(Module *module = modules->root; !is_nil_module(module); module = module->next, ++thread_idx)
		{
			d_assert(args);
			args[thread_idx].arena     = scratch_start(arena);
			args[thread_idx].buffer    = module->buffer;
			args[thread_idx].result    = push_struct_zero(arena, TokenList);
			module_threads[thread_idx] = thread_launch(arena, mt_lexer_tokenize, &args[thread_idx]);
		}
		
		thread_idx = 0;
		for(Module *module = modules->root; !is_nil_module(module); module = module->next, ++thread_idx)
		{
			b32 ok = thread_join(module_threads[thread_idx]);
			d_assert(ok);
			module->token_list = args[thread_idx].result;
		}
	}
	
	{ //- parser
		
		AstArg *args = push_array_zero(arena, AstArg, count);
		u64 thread_idx = 0;
		
		for(Module *module = modules->root; !is_nil_module(module); module = module->next, ++thread_idx)
		{
			d_assert(args);
			
			args[thread_idx].arena     = scratch_start(arena);
			args[thread_idx].list      = module->token_list;
			args[thread_idx].result    = push_struct_zero(arena, Ast);
			module_threads[thread_idx] = thread_launch(arena, mt_parse_tokens, &args[thread_idx]);
		}
		
		thread_idx = 0;
		
		for(Module *module = modules->root; !is_nil_module(module); module = module->next, ++thread_idx)
		{
			b32 ok = thread_join(module_threads[thread_idx]);
			d_assert(ok);
			module->ast = args[thread_idx].result;
		}
	}
	
	print("{}\n", modules->count);
	
	return 0;
	
}
