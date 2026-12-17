#ifndef FAJR_LEXER_H
#define FAJR_LEXER_H

typedef struct Token Token;
typedef struct TokenNode TokenNode;
typedef struct BufferProperties BufferProperties;
typedef struct TokenList TokenList;

#define debug_str8_diff(tree, arena, diff_size) lexer_debug_str8_diff(tree, arena, (diff_size), __FUNCTION__)

#define token_node_contains_flag(node, flag)	  \
if(((node->flags) & (flag)) != (0))		\
return false

#define fill_token_node_field_with_nil_node(field)		    \
if(node->field == NULL || !is_nil_token_node(node)) \
node->field = &nil_token_node;

enum TokenType: u32
{
    TokenType_None = 0,
	
	TokenType_Double_Equal,
	TokenType_Not_Equal,
	TokenType_Greater_Equal,
	TokenType_Lesser_Equal,
	TokenType_Plus_Equal,
	TokenType_Minus_Equal,
	TokenType_Star_Equal,
	TokenType_Slash_Equal,
	TokenType_Right_Shift,
	TokenType_Left_Shift,
	TokenType_Double_Ampersand,
	TokenType_Double_Pipe,
	TokenType_Arrow,
	
	TokenType_Identifier,
	TokenType_Keyword,
	TokenType_Number,
	TokenType_Delimiter,
	
};

#define KEYWORD_LIST(action)  \
action(None,   "")             \
action(Struct, "struct")       \
action(While,  "while")        \
action(Return, "return")       \
action(For,    "for")          \
action(Import, "import")       \
action(Switch, "switch")       \
action(Case,   "case")         \
action(Defer,  "defer")        \
action(Enum,   "enum")

#define MAKE_ENUM(name, string) Keyword_##name,
#define MAKE_STRING(name, string) str8(string),

enum Keyword : u32
{
	KEYWORD_LIST(MAKE_ENUM)
		Keyword_Count,
};

global_variable String8 reserved_words[] = {
	
	KEYWORD_LIST(MAKE_STRING)
};


static_assert(array_count(reserved_words) == Keyword_Count);

struct Token
{
    enum TokenType type;
    u64            line;
	Keyword keyword;
	String8 value;
};

struct TokenNode
{
    TokenNode *next;
    TokenNode *previous;
    Token *token;
    u64 buffer_index;
};

struct BufferProperties
{
    u64 newlines;
};

struct TokenList
{
    TokenNode *first;
    TokenNode *last;
	TokenNode *current;
    u64 index;
	u64 size;
};

// TODO: refactor first to root or something
#define for_token_node(name, list, nil) \
for(decltype((list->first)) name= (list)->first; name != NULL && name != (nil); name = name->next)


// multithreading
typedef struct LexArg LexArg;
struct LexArg
{
	ScratchArena  arena;
	String8       buffer;
	TokenList     *result;
};

ReadOnly global_variable Token nil_token = {};
ReadOnly global_variable TokenNode nil_token_node = {};
ReadOnly global_variable TokenList nil_token_list = {};

#endif
