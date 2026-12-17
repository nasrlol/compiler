#ifndef FAJR_MESSAGES_H
#define FAJR_MESSAGES_H

global_variable String8List *errors;
global_variable String8List *warnings;

internal void report_warning(Arena *arena, String8List *warning_list);
internal void report_error(Arena *arena, String8List *error_list);

#define push_warning(message) push_warning_impl(global_arena, warnings, message)
#define push_error(message) push_error_impl(global_arena, errors, message)

#if DEBUG // DEBUG

#define panic(panic_message)                      \
do {                                          \
log_info(panic_message "\n"                    \
"panic information: \n" \
"function:\t%s\n"       \
"file:\t\t%s\n"          \
"line:\t\t%d",\
__PRETTY_FUNCTION__, __FILE_NAME__, __LINE__);              \
os_exit(0);                                \
} while (0);

#else

#define panic(panic_message) \
do {                     \
log_info(panic_message);  \
breakpoint();        \
} while (0);

#endif

#define push_error_impl(global_arena, error_list, message)          \
do {                                                        \
if(error_list != NULL) {                               \
errors_list = push_struct(global_arena, String8List) \
}                                                       \
str8_list_push_node(error_list, str8_node(message));    \
} while (0);

#define push_warning_impl(global_arena, error_list, message)        \
do {                                                        \
if(error_list != NULL) {                               \
errors_list = push_struct(global_arena, String8List) \
}                                                       \
str8_list_push_node(error_list, str8_node(message));    \
} while (0);

internal void report_warning(Arena *arena, String8List *warning_list)
{
	u64 total_size = 0;
	
	for_str8_node(warning_list, current) {
		total_size += current->value.size;
	}
	
	String8 big_buffer = push_string8(arena, total_size);
	for_str8_node(warning_list, current) {
		str8_append(&big_buffer, str8("Warning: "));
		str8_append(&big_buffer, current->value);
		str8_append(&big_buffer, str8("\n"));
	}
	log_str8(big_buffer);
}

internal void report_error(Arena *arena, String8List *error_list)
{
	u64 total_size = 0;
	for_str8_node(error_list, current) {
		total_size += current->value.size;
	}
	
	String8 big_buffer = push_string8(arena, total_size);
	for_str8_node(error_list, current) {
		str8_append(&big_buffer, str8("Error: "));
		str8_append(&big_buffer, current->value);
		str8_append(&big_buffer, str8("\n"));
	}
	log_str8(big_buffer);
}

#endif
