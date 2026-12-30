#include <limits.h>
#include <math.h>

#include "run.h"

#define EPS ((double)(1e-9))

static double fact(double n);

double run (ast_node *root) {
	assert(root);

	double cond;
	double lhs, rhs;

	switch (root->tag) {
        break; case AST_NUMBER:
		return root->value;
        break; case AST_NEGATE:
		return - run(root->operand);
        break; case AST_COND:
		cond = run(root->cond);
		return fabs(cond) < EPS ? run(root->othw) : run(root->then);
        break; case AST_ADD:
		lhs = run(root->lhs), rhs = run(root->rhs);
		return lhs + rhs;
        break; case AST_SUB:
		lhs = run(root->lhs), rhs = run(root->rhs);
		return lhs - rhs;
        break; case AST_MULT:
		lhs = run(root->lhs), rhs = run(root->rhs);
		return lhs * rhs;
        break; case AST_DIV:
		lhs = run(root->lhs), rhs = run(root->rhs);
		return lhs / rhs;
        break; case AST_FACT:
		return fact(run(root->operand));
        break; case AST_VAR: case AST_FUNC:
		return nan("variable");
          break;
        }

        return nan("run_error");
}

static double fact (double n) {
	if (isnan(n)) return n;
	if (n > LLONG_MAX) return nan("fact");
	double ret = 1;
	i64 lim = floor(n);
	for (i64 i=2; i<=lim; ++i) ret *= i;
	return ret;
}
