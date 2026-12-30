#include "token.h"

static bool isiden (char c) {
	return isalpha(c) or isdigit(c) or c == '_';
}

token
peek_token (tok_input *in)
{
	const char *beg = in->begin, *end = beg + in->length, *buf;
	token_tag tag = TOK_ERROR;

	while (beg < end and isspace(*beg)) ++beg;
	if (beg >= end) return (token){ .tag = TOK_EOF };

	buf = beg;
	switch (*beg) {
	break; case '+': buf = beg + 1; tag = TOK_PLUS;
	break; case '-': buf = beg + 1; tag = TOK_MINUS;
	break; case '*': buf = beg + 1; tag = TOK_STAR;
	break; case '/': buf = beg + 1; tag = TOK_SLASH;
	break; case '(': buf = beg + 1; tag = TOK_LEFT_PAREN;
	break; case ')': buf = beg + 1; tag = TOK_RIGHT_PAREN;
	break; case '?': buf = beg + 1; tag = TOK_QUEST;
	break; case ':': buf = beg + 1; tag = TOK_COLON;
	break; case '!': buf = beg + 1; tag = TOK_BANG;
	break; case ',': buf = beg + 1; tag = TOK_COMMA;
	break; case '0' ... '9':
		strtod(beg, (char**)&buf); tag = TOK_NUMBER;
	break; case 'a' ... 'z': case 'A' ... 'Z': case '_':
		while (buf < end and isiden(*buf)) ++buf;
		tag = TOK_IDEN;
	break; default: tag = TOK_ERROR;
	}

	return (token){ .lexeme = str_span(beg, buf), .tag = tag };
}

token
pop_token (tok_input *in)
{
	token tok = peek_token(in);
	if (tok.tag == TOK_ERROR) return tok;
	if (tok.tag == TOK_EOF) *in = (str_view){};
	else *in = str_span(tok.lexeme.begin + tok.lexeme.length,
			in->begin + in->length);
	return tok;
}
