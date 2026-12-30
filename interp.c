#include <stdio.h>

#define DEBUG

#include "base.h"
#include "ast.h"
#include "run.h"

char perm_buf[64ll << 20];
arena perm[1] = {{ .begin = perm_buf, .end = perm_buf + sizeof(perm_buf) }};

int main (int argc, char **argv)
{
	str_view in = {};
	for (i32 i=1; i<argc; ++i) {
		if (i > 1) in = str_cat(in, S(" "), perm);
		in = str_cat(in, str_cstr(argv[i]), perm);

	}
	printf("Input: '%.*s'\n", SFmt(in));
	
	ast_node *root = parse(in, perm);
	if (not root) {
		printf("Parsing error\n");
		return 1;
	}

#if defined(DEBUG)
	print_ast(root, 0, "");
#endif
	printf("Result: %.2lf\n", run(root));
}
