#pragma once

#include "base.h"

#define TOK_LEN ((i32)(TOK_IDEN + 1))
typedef enum {
	TOK_ERROR /* = 0 */, TOK_EOF,
	TOK_PLUS, TOK_MINUS, TOK_STAR, TOK_SLASH,
	TOK_LEFT_PAREN, TOK_RIGHT_PAREN,
	TOK_QUEST, TOK_COLON, TOK_BANG, TOK_COMMA,
	TOK_NUMBER, TOK_IDEN,
} token_tag;

typedef struct {
	str_view lexeme; token_tag tag;
} token;

typedef str_view tok_input;

token peek_token(tok_input *in);
token pop_token(tok_input *in);
