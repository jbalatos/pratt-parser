#include "ast.h"

typedef enum {
	PREC_NONE,
	PREC_COND,
	PREC_SUM,
	PREC_PROD,
	PREC_PREFIX,
	PREC_FACT,
	PREC_GROUP,
} precedence;

static ast_node * parse_expr(tok_input *in, arena *perm, precedence prec);

static ast_node * parse_args(tok_input *in, token tok, ast_node *lhs, arena *perm);
static ast_node * parse_binary(tok_input *in, token tok, ast_node *lhs, arena *perm);
static ast_node * parse_cond(tok_input *in, token tok, ast_node *lhs, arena *perm);
static ast_node * parse_fact(tok_input *in, token tok, ast_node *lhs, arena *perm);
static ast_node * parse_func(tok_input *in, token tok, ast_node *lhs, arena *perm);
static ast_node * parse_group(tok_input *in, token tok, ast_node *lhs, arena *perm);
static ast_node * parse_negate(tok_input *in, token tok, ast_node *lhs, arena *perm);
static ast_node * parse_number(tok_input *in, token tok, ast_node *lhs, arena *perm);
static ast_node * parse_var(tok_input *in, token tok, ast_node *lhs, arena *perm);

typedef ast_node * (*parse_fn)(tok_input *, token, ast_node *, arena *);
typedef struct {
	parse_fn prefix, infix;
	struct {
		precedence left, right;
	} prec;
} parser_rules;

#define NONE     LEFT
#define LEFT(p)  { (p), (p) + 1 }
#define RIGHT(p) { (p), (p) }
static parser_rules rules[TOK_LEN] = {
	[TOK_IDEN]       = { parse_var   , NULL        , NONE(PREC_NONE)  },
	[TOK_NUMBER]     = { parse_number, NULL        , NONE(PREC_NONE)  },
	[TOK_MINUS]      = { parse_negate, parse_binary, LEFT(PREC_SUM)   },
	[TOK_PLUS]       = { NULL        , parse_binary, LEFT(PREC_SUM)   },
	[TOK_STAR]       = { NULL        , parse_binary, LEFT(PREC_PROD)  },
	[TOK_SLASH]      = { NULL        , parse_binary, LEFT(PREC_PROD)  },
	[TOK_LEFT_PAREN] = { parse_group , parse_func  , NONE(PREC_GROUP) },
	[TOK_BANG]       = { NULL        , parse_fact  , NONE(PREC_FACT)  },
	[TOK_QUEST]      = { NULL        , parse_cond  , RIGHT(PREC_COND) },
};
#undef NONE
#undef LEFT
#undef RIGHT

static bool parse_ok;
void error (token tok, const char *msg) {
	if (not parse_ok) return;
	parse_ok = false;
	fprintf(stderr, "Error at ");
	if (tok.tag == TOK_EOF) fprintf(stderr, "<end-of-file>: ");
	else fprintf(stderr, "'%.*s': ", SFmt(tok.lexeme));
	if (msg) fprintf(stderr, "%s\n", msg);
}

ast_node * parse (str_view src, arena *perm) {
	parse_ok = true;
	tok_input in[1] = { src };
	ast_node *ret = parse_expr(in, perm, PREC_NONE);

	token tok = peek_token(in);
	if (tok.tag != TOK_EOF) error(tok, "Expected end-of-file");

	return parse_ok ? ret : NULL;
}

void print_ast (ast_node *node, i32 depth, const char *pref) {
	if (not depth) printf("== AST ==\n");
	for (i32 i=0; i<depth; ++i) printf("|   ");
	if (pref) printf("%s ", pref);

	if (not node) return (void)printf("(nil)");

	switch (node->tag) {
        break; case AST_NUMBER:
		printf("literal '%.2lf'\n", node->value);
        break; case AST_NEGATE:
		printf("NEGATE\n"); print_ast(node->operand, depth + 1, "");
        break; case AST_COND:
		printf("CONDITIONAL\n");
		print_ast(node->cond, depth + 1, "[IF]");
		print_ast(node->then, depth + 1, "[THEN]");
		print_ast(node->othw, depth + 1, "[ELSE]");
        break; case AST_ADD:
		printf("ADD\n");
		print_ast(node->lhs, depth + 1, "[LHS]");
		print_ast(node->rhs, depth + 1, "[RHS]");
        break; case AST_SUB:
		printf("SUB\n");
		print_ast(node->lhs, depth + 1, "[LHS]");
		print_ast(node->rhs, depth + 1, "[RHS]");
        break; case AST_MULT:
		printf("MULT\n");
		print_ast(node->lhs, depth + 1, "[LHS]");
		print_ast(node->rhs, depth + 1, "[RHS]");
        break; case AST_DIV:
		printf("DIV\n");
		print_ast(node->lhs, depth + 1, "[LHS]");
		print_ast(node->rhs, depth + 1, "[RHS]");
        break; case AST_VAR:  printf("VARIABLE '%.*s'\n", SFmt(node->var_name));
        break; case AST_FUNC:
		printf("FUNCTION\n");
		print_ast(node->lhs, depth + 1, "[FUNC]");
		for (ast_node *arg = node->rhs; arg; arg = arg->next)
			print_ast(arg, depth + 1, "[ARG]");
        break; case AST_FACT:
		printf("FACT\n");
		print_ast(node->operand, depth + 1, "");
          break;
        }
}

static ast_node * parse_args (tok_input *in, token tok, ast_node *lhs, arena *perm) {
	if (peek_token(in).tag == TOK_RIGHT_PAREN) {
		pop_token(in);
		return NULL;
	}
	ast_node *head = parse_expr(in, perm, PREC_NONE);
	ast_node **tail = &head->next;

	while ((tok = peek_token(in)).tag != TOK_RIGHT_PAREN) {
		if (tok.tag != TOK_COMMA) error(tok, "Expected ,");
		pop_token(in);
		ast_node *node = parse_expr(in, perm, PREC_NONE);
		node->next = NULL;
		tail[0] = node;
		tail = &node->next;
	}
	if ((tok = pop_token(in)).tag != TOK_RIGHT_PAREN) error(tok, "Expected )");
	return head; (void)lhs;
}

static ast_node * parse_binary (tok_input *in, token tok, ast_node *lhs, arena *perm) {
	ast_node *ret = alloc(perm, ast_node);
	ret->lhs = lhs;
	ret->rhs = parse_expr(in, perm, rules[tok.tag].prec.right);
	switch (tok.tag) {
	break; case TOK_PLUS : ret->tag = AST_ADD;
	break; case TOK_MINUS: ret->tag = AST_SUB;
	break; case TOK_STAR : ret->tag = AST_MULT;
	break; case TOK_SLASH: ret->tag = AST_DIV;
	break; default: unreachable();
	}
	return ret;
}

static ast_node * parse_cond (tok_input *in, token tok, ast_node *lhs, arena *perm) {
	ast_node *ret = alloc(perm, ast_node);
	ret->tag = AST_COND; ret->cond = lhs;
	ret->then = parse_expr(in, perm, PREC_COND);
	if ((tok = pop_token(in)).tag != TOK_COLON) error(tok, "Expected :");
	ret->othw = parse_expr(in, perm, PREC_COND);
	return ret;
}

static ast_node * parse_expr (tok_input *in, arena *perm, precedence prec) {
	token tok = pop_token(in); parse_fn callback = rules[tok.tag].prefix;
	if (not callback) error(tok, "Unexpected token at start of expression");
	ast_node *node = callback(in, tok, NULL, perm);

	while (tok = peek_token(in), true) {
		if (prec > rules[tok.tag].prec.left) break;
		if (not (callback = rules[tok.tag].infix)) break;
		node = callback(in, pop_token(in), node, perm);
	}
	return node;
}

static ast_node * parse_fact (tok_input *in, token tok, ast_node *lhs, arena *perm) {
	ast_node *ret = alloc(perm, ast_node);
	ret->tag = AST_FACT, ret->operand = lhs;
	return ret; (void)in, (void)tok;
}

static ast_node * parse_func (tok_input *in, token tok, ast_node *lhs, arena *perm) {
	ast_node *ret = alloc(perm, ast_node);
	ret->tag = AST_FUNC; ret->lhs = lhs;
	ret->rhs = parse_args(in, tok, NULL, perm);
	return ret; (void)(tok);
}

static ast_node * parse_group (tok_input *in, token tok, ast_node *lhs, arena *perm) {
	ast_node *ret = parse_expr(in, perm, PREC_NONE);
	if ((tok = pop_token(in)).tag != TOK_RIGHT_PAREN) error(tok, "Expected )");
	return ret; (void)lhs;
}

static ast_node * parse_negate (tok_input *in, token tok, ast_node *lhs, arena *perm) {
	ast_node *ret = alloc(perm, ast_node);
	ret->tag = AST_NEGATE, ret->operand = parse_expr(in, perm, PREC_PREFIX);
	return ret; (void)(tok), (void)(lhs);
}

static ast_node * parse_number (tok_input *in, token tok, ast_node *lhs, arena *perm) {
	ast_node *ret = alloc(perm, ast_node);
	ret->tag = AST_NUMBER;
	ret->value = str_to_double(tok.lexeme, NULL); // strtod
	return ret; (void)(in), (void)(lhs);
}

static ast_node * parse_var (tok_input *in, token tok, ast_node *lhs, arena *perm) {
	ast_node *ret = alloc(perm, ast_node);
	ret->tag = AST_VAR;
	ret->var_name = tok.lexeme;
	return ret;
	(void)(in), (void)(lhs), (void)(perm);
}

