#ifndef RACCOON_FUNC_H
#define RACCOON_FUNC_H

#include "basicblock.h"

struct value_list {
    struct value *head;
};

struct function {
    struct value val;
    const char *name;
    struct value_list params;
    struct value_list vars;
    struct basicblock_list bbs;
};

#define FN_FOREACH_VAR(fn, it) LL_FOREACH((fn).vars, it)

struct basicblock *function_add_bb(struct function *fn);

struct value *function_add_var(struct function *fn, struct type ty);

struct value *function_add_param(struct function *fn, struct type ty);

void var_print(FILE *restrict f, const struct value *var);

void function_clear_scratchpad(struct function *f);

void function_print(FILE *restrict f, const struct function *fn);

void function_free(struct function *fn);

#endif