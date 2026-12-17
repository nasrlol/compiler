#ifndef EDITOR_PARSER_H
#define EDITOR_PARSER_H

// typedef enum AstNodeType AstNodeType;
enum AstNodeType {
	AstNodeType_Literal,
	AstNodeType_IdentExpr, // TODO: evaluate this in an expression pass
	AstNodeType_Binary,
	AstNodeType_Assignment,
	AstNodeType_Return,
	AstNodeType_Function,
};

typedef struct AstNode AstNode;
struct AstNode {
	AstNode    *first;
	AstNode    *last;
	AstNode    *parent;
	AstNode    *next;
	AstNodeType type;
};

typedef struct Ast Ast;
struct Ast {
	AstNode     *root;
	AstNode     *current;
	String8List *symbols;
};

ReadOnly global_variable AstNode nil_ast_node = {
	&nil_ast_node, // first
	&nil_ast_node, // last
	&nil_ast_node, // parent
	&nil_ast_node, // next
};

ReadOnly global_variable Ast nil_ast = {
	&nil_ast_node, // root
	&nil_ast_node, // current
};

#define peek_forward(node, type, nil_node)                          \
for(;(node) && (node) != &(nil_node); (node) = (node)->next)  \
if((node)->token->type == (type))                              \
break;

#define fill_ast_node_field_with_nil_node(node, field)       \
if(node->field == NULL || !is_nil_ast_node(node)) \
node->field = &nil_ast_node;


#endif
