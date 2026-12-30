#pragma once

#include "base.h"
#include "token.h"

#define AST_LEN ((i32)(AST_NEGATE + 1))
typedef enum {
	AST_NUMBER, AST_VAR, AST_FUNC,
	AST_ADD, AST_SUB, AST_MULT, AST_DIV,
	AST_NEGATE, AST_FACT, AST_COND,
} ast_node_tag;

typedef struct ast_node ast_node;
struct ast_node {
	union {
		struct { ast_node *lhs, *rhs; };
		struct {
			ast_node *cond, *then, *othw;
		};
		str_view var_name;
		ast_node *operand;
		struct {
			double value;
			ast_node *next;
		};
	};
	ast_node_tag tag;
};

void       error(token tok, const char *msg); 
ast_node * parse(str_view src, arena *perm);

#if defined(DEBUG)
void print_ast
	(ast_node *node, i32 depth, const char *pref);
#endif

