#ifndef BASE_STRING_H
#define BASE_STRING_H

//- cstring

typedef char *cstring;

// - str8
typedef struct String8  String8;
typedef struct String16 String16;
typedef struct String32 String32;

typedef struct String8Node  String8Node;
typedef struct String16Node String16Node;
typedef struct String32Node String32Node;

typedef struct String8List  String8List;
typedef struct String16List String16List;
typedef struct String32List String32List;

typedef struct String8Array String8Array;
typedef struct String16Array String16Array;
typedef struct String32Array String32Array;

//- strings

struct String8 {
	u8 *data;
	u64 size;
};

struct String16 {
	u16 *data;
	u64  size;
};

struct String32 {
	u32 *data;
	u64  size;
};

//- nodes
struct String8Node {
	String8Node *next;
	String8      value;
};

struct String16Node {
	String16Node *next;
	String16      string;
};

struct String32Node {
	String32Node *next;
	String32      value;
};

//- lists
struct String8List {
	String8Node *first;
	String8Node *last;
	u64          count;
};

struct String16List {
	String16Node *first;
	String16Node *last;
	u64           count;
};

struct String32List {
	String32Node *first;
	String32Node *last;
	u64           count;
};

//- arrays


struct String8Array {
	u64 size;
	u64 index;
	String8 *array;
};

struct String16Array {
	u64 size;
	u64 index;
	String16 *array;
};


struct String32Array {
	u64 size;
	u64 index;
	String32 *array;
};


//- nil / zero-value checks and constructors
internal b32     is_nil_str8(String8 *a);
internal b32     is_nil_str8_node(String8Node *a);
internal b32     is_nil_str16(String16 *a);
internal b32     is_nil_str16_node(String16Node *a);
internal b32     is_nil_str32(String32 *a);
internal b32     is_nil_str32_node(String32Node *a);
internal String8 str8_zero();

//- str8 copy / clone / append
internal String8 str8_clone(Arena *arena, String8 *src);
internal void    str8_copy(String8 *dest, String8 *src);
internal b32     str8_append(String8 *dest, String8 src);
internal b32     str8_append_char(String8 *dest, u8 src);
internal b32     str8_insert(Arena *arena, String8 *dest, String8 *src, u64 pos);

//- str8 trim / chop
internal void    str8_trim_left(String8 *buffer);
internal void    str8_trim_right(String8 *buffer);
internal b32     str8_trim(String8 buffer);
internal String8 str8_cut_offset(Arena *arena, String8 buffer, u64 start, u64 end);
internal String8 str8_cut_match(Arena *arena, String8 buffer, String8 start, String8 end);
internal String8 str8_chop_left(String8 buffer, u64 count);
internal String8 str8_chop_right(String8 buffer, u64 count);

//- str8 substrings, matching, search
internal String8 str8_create_substr(String8 *buffer, u64 left_offset, u64 right_offset);
internal b32     str8_is_match(String8 a, String8 b);
internal b32     str8_is_any_match(String8 a, String8 b);
internal b32     str8_find(String8 *buffer, u64 start_pos, String8 element, u64 *out);
internal b32     str8_is_digit(String8 a, u64 start_pos);
internal b32     str8_is_empty(String8 *buffer);
internal b32     str8_is_whitespace(String8 buffer);
internal b32     str8_find_needle(String8 *buffer, u64 start_pos, u8 *needle, u64 *pos);
internal b32     str8_find_last(String8 *buffer, String8 element, u64 *out);
internal b32     str8_find_all(Arena *arena, String8 *buffer, u64 start_pos, String8 element, String8List *out);
internal b32     str8_replace(String8 buffer, String8 element, u64 start_pos);
internal b32     str8_prefix(Arena *arena, String8 *buffer, String8 *prefix);
internal b32     str8_starts_with(String8 buffer, String8 prefix);
internal String8 str8_get_file_extension(String8 buffer);

//- str8 list
internal b32  str8_list_push_node(String8List *list, String8Node *node);
internal void str8_pop_node(String8List *list);
internal void str8_list_remove_node(String8List *list, String8Node *node);

//- str16 / str32 trim, chop and substrings
internal void     str16_trim_left(String16 *buffer);
internal void     str32_trim_left(String32 *buffer);
internal String16 str16_chop_left(String16 buffer, u64 count);
internal String16 str16_chop_right(String16 buffer, u64 count);
internal String16 str16_create_substr(String16 *buffer, u64 left_offset, u64 right_offset);
internal String32 str32_chop_left(String32 buffer, u64 count);
internal String32 str32_chop_right(String32 buffer, u64 count);
internal String32 str32_create_substr(String32 *buffer, u64 left_offset, u64 right_offset);

//- null-termination helpers
internal cstring null_terminate(Arena *arena, String8 *buffer);
internal String8 remove_null_terminator(Arena *arena, String8 c);

//- convert

internal cstring str8_to_cstring(Arena *arena, String8 *buffer);
internal int     str8_to_int(String8 *buffer);

//- cstring character classification
internal b32 cstring_is_digit(u8 point);
internal b32 cstring_is_alpha(u8 point);
internal b32 cstring_is_alpha_num(u8 point);
internal b32 cstring_is_whitespace(u8 point);
internal b32 cstring_is_slash(u8 point);
internal b32 cstring_is_newline(u8 point);



//- cstring matching, length, search
internal b32 cstring_is_match(u8 *a, u8 *b);
internal b32 cstring_any_match(u8 *a, u8 *b);
internal u64 cstring8_length(u8 *c);
internal u64 cstring16_length(u16 *c);
internal u64 cstring32_length(u32 *c);
internal u64 cstring8_find(u8 *buffer, u8 *element);
internal u64 cstring8_find_new_line(u8 *buffer);
internal u64 cstring8_find_needle(u8 *buffer, u8 needle);

//-

#if COMPILER_GCC || COMPILER_CLANG
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wconversion"
#endif

//-
ReadOnly global_variable String8  nil_str8  = {NULL, 0};
ReadOnly global_variable String16 nil_str16 = {NULL, 0};
ReadOnly global_variable String32 nil_str32 = {NULL, 0};

ReadOnly global_variable String8Node  nil_str8_node  = {NULL, {}};
ReadOnly global_variable String16Node nil_str16_node = {NULL, {}};
ReadOnly global_variable String32Node nil_str32_node = {NULL, {}};
ReadOnly global_variable String8List  nil_str8_list  = {NULL, {}};
ReadOnly global_variable String16List nil_str16_list = {NULL, {}};
ReadOnly global_variable String32List nil_str32_list = {NULL, {}};

//- macros
#define push_string8(arena, count) {(u8 *)(push_array_zero(arena, u8, (count))), (u64)(count)}
#define push_string16(arena, count) {(u16 *)(push_array_zero(arena, u16, (count))), (u64)(count)}
#define push_string32(arena, count) {(u32 *)(push_array_zero(arena, u32, (count))), (u64)(count)}

// TODO: is this null terminated? this is generally a concept i struggle with. when is the string
// null terminated and when not. because in thi case I am the one passing a string "/" or something
// like that. is that null terminated or not?
#define to_string8(data)                                  \
String8                                              \
{                                                    \
(u8 *)(data), (u64)(cstring8_length((u8 *)data)) \
}
#define to_string16(data)                                    \
String16                                                \
{                                                       \
(u16 *)(data), (u64)(cstring16_length((u16 *)data)) \
}
#define to_string32(data)                                    \
String32                                                \
{                                                       \
(u32 *)(data), (u64)(cstring32_length((u32 *)data)) \
}

#define str8(buffer) to_string8(buffer)
#define str16(buffer) to_string16(buffer)
#define str32(buffer) to_string32(buffer)

#define to_string8_size(data, size) \
String8                       \
{                             \
(u8 *)(data), (u64)(size) \
}
#define to_string16_size(data, size) \
String16                       \
{                              \
(u16 *)(data), (u64)(size) \
}
#define to_string32_size(data, size) \
String32                       \
{                              \
(u32 *)(data), (u64)(size) \
}

#define to_string8_node(string)  \
String8Node                \
{                          \
&nil_str8_node, string \
}
#define to_string16_node(string) \
String16Node               \
{                          \
&nil_str8_node, string \
}
#define to_string32_node(string) \
String32Node               \
{                          \
&nil_str8_node, string \
}

#define str8_node(text) to_string8_node(str8(text))
#define str16_node(text) to_string16_node(str16(text))
#define str32_node(text) to_string32_node(str32(text))

#define loop(expr, exec) for(; expr; exec)

// arbitratry amount of parameters can be passed to this function
// TODO: put the index name as a paramter so that the reference can be made later without it being
// so hidden

#define for_str8_chop_left(index, buffer, count) for_str8_chop(index, buffer, count, str8_chop_left)

#define for_str8_chop_right(index, buffer, count) \
for_str8_chop(index, buffer, count, str8_chop_right)

// NOTE: we face an issue with returning an rvalue. to solve this we should only use the pointer
// functions that we create (str8_chop_left_ptr and str8_chop_right_ptr)
#define for_str8_chop(index, buffer, count, function)                         \
for(u64 index = 0; (index < (buffer.size)) && ((buffer.size) > (count)); \
function((buffer), (count)), ++index)

#define for_str8_arb_fn(expr, function, ...) loop(expr, function(__VA_ARGS__))

#define for_str8_match(buffa, buffb) loop(str8_is_match(buffa, buffb), str8_chop_left(buffa, 1))

#define for_str8_node(str8_list, current)                                     \
for(String8Node *current = str8_list->first; !is_nil_str8_node(current); \
current              = current->next)

#define for_node(name, list, nil) \
for(__typeof__((list->root)) name= (list)->root; name != NULL && name != (nil); name = name->next)


internal b32 is_nil_str8(String8 *a);
internal b32 is_nil_str8_node(String8Node *a);
internal b32 is_nil_str16(String16 *a);
internal b32 is_nil_str16_node(String16Node *a);
internal b32 is_nil_str32(String32 *a);
internal b32 is_nil_str32_node(String32Node *a);

#if COMPILER_GCC
#pragma GCC diagnostic pop
#endif

#define Str8Fmt "%.*s"
#define str8_arg(buffer) (int)((buffer).size), (char *)((buffer).data)

//- arrays

internal String8Array str8_array_reserve(Arena *arena, u64 count);
internal String8Array str8_array_from_list(Arena *arena, String8List *list);
internal String8Array str8_array_slice(String8Array array, u64 first, u64 count);
internal void str8_concat_list(String8List *a, String8List *b);

#define for_str8_array(array, it)					\
for(String8 *it = (array).v; it < (array).v + (array).count; ++it)

#define str8_array_alloc(arena,  size) String8Array { \
.size = (size), \
.index = 0, \
.array = push_array_zero(arena, String8, (size)), }

#define str16_array_alloc(arena, size)
#define str32_array_alloc(arena, size)



#endif
