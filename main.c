// cc -Wall -Wextra -o a.out main.c

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
  EXPR_VAR, // x
  EXPR_FUN, // \x.x
  EXPR_APPLICATION, // (\x.x) a
} Expr_Kind;

typedef struct Expr Expr;

typedef struct {
  char* arg;
  Expr *body;
} Expr_Fun;

struct Expr {
  Expr_Kind kind;
  union {
    char* var;
    Expr_Fun fun;
    struct {
      Expr *lhs;
      Expr *rhs;
    } application;
  } as;
};

Expr *var(char *name) {
  Expr *expr = malloc(sizeof(*expr));
  assert(expr != NULL);
  expr->kind = EXPR_VAR;
  expr->as.var = strdup(name);
  return expr;
}

Expr *fun(char* arg, Expr *body) {
  Expr *expr = malloc(sizeof(*expr));
  assert(expr != NULL);
  expr->kind = EXPR_FUN;
  expr->as.fun.arg = arg;
  expr->as.fun.body = body;
  return expr;
}

Expr *app(Expr *lhs, Expr *rhs) {
  Expr *expr = malloc(sizeof(*expr));
  assert(expr != NULL);
  expr->kind = EXPR_APPLICATION;
  expr->as.application.lhs = lhs;
  expr->as.application.rhs = rhs;
  return expr;
}

void display(Expr *expr) {
  switch(expr->kind) {
  case EXPR_VAR:
    printf("%s", expr->as.var);
    break;
  case EXPR_FUN:
    printf("(\\%s", expr->as.fun.arg);
    printf(".");
    display(expr->as.fun.body);
    printf(")");
    break;
  case EXPR_APPLICATION:
    printf("(");
    display(expr->as.application.lhs);
    printf(" ");
    display(expr->as.application.rhs);
    printf(")");
    break;
  }
}

typedef struct {
  Expr* expr;
  bool applied;
} Result;

Result mk_result(Expr* expr, bool applied) {
  return (Result) {
    .expr = expr,
    .applied = applied,
  };
}

Expr* floodChange(Expr *inside, char* this, Expr* that) {
  switch(inside->kind) {
  case EXPR_VAR:
    if (strcmp(inside->as.var, this) == 0) {
      return that;
    }
    return inside;
  case EXPR_FUN:
    Expr_Fun expr_fun = inside->as.fun;
    if (strcmp(expr_fun.arg, this) == 0) {
      return inside;
    }
    return fun(expr_fun.arg, floodChange(expr_fun.body, this, that));
  case EXPR_APPLICATION:
    return app(floodChange(inside->as.application.lhs, this, that), floodChange(inside->as.application.rhs, this, that));
  }
}

Expr* apply(Expr_Fun expr_fun, Expr* with) {
  switch(expr_fun.body->kind) {
  case EXPR_VAR:
    if (strcmp(expr_fun.arg, expr_fun.body->as.var) == 0) {
      return with;
    }
    return fun(expr_fun.arg, expr_fun.body);
  case EXPR_FUN:
    return floodChange(expr_fun.body, expr_fun.arg, with);
  case EXPR_APPLICATION:
    return app(
               floodChange(expr_fun.body->as.application.lhs, expr_fun.arg, with),
               floodChange(expr_fun.body->as.application.rhs, expr_fun.arg, with)
               );
  }
}

Result eval1(Expr* expr) {
  switch(expr->kind) {
  case EXPR_VAR:
  case EXPR_FUN:
    return mk_result(expr, false);
  case EXPR_APPLICATION:
    Result result = eval1(expr->as.application.lhs);
    if(result.applied) {
      return result;
    }
    result = eval1(expr->as.application.rhs);
    if(result.applied) {
      return result;
    }
    // after fully evaluating the LHS and RHS to the point where the LHS no longer changes the LHS is required to be a function
    printf("%p\n", expr->as.application.lhs->kind);
    Expr* replaced = apply(expr->as.application.lhs->as.fun, expr->as.application.rhs);
    return mk_result(replaced, true);
  }
}


int main() {
  Expr* zero = fun("f", fun("x", var("x")));

  Expr* plusone = fun("N", fun("f", fun("x", app(var("f"), app(var("N"), var("x"))))));

  Expr* expr = app(plusone, app(plusone, zero));

  Result result = mk_result(expr, true);
  while(result.applied) {
    display(result.expr);
    printf("\n================\n");
    result = eval1(result.expr);
  }
  printf("Final output: ");
  display(result.expr);
  printf("\n");
}
