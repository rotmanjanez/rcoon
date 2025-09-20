#include "func.h"

struct basicblock *function_add_bb(struct function *fn) {
    struct basicblock *bb = LL_NEW_NODE(fn->bbs);

    if (bb) {
        *bb = basicblock_construct();
        LL_ADD_BACK(fn->bbs, bb);
    }

    return bb;
}

struct value *_function_add_var(struct value_list *l, struct type ty,
                                enum ValueKind kind) {
    struct value *v = LL_NEW_NODE(*l);

    if (v) {
        *v = value_construct(ty, kind);
        LL_ADD_BACK(*l, v);
    }

    return v;
}

struct value *function_add_var(struct function *fn, struct type ty) {
    return _function_add_var(&fn->vars, ty, VALUE_VAR);
}

struct value *function_add_param(struct function *fn, struct type ty) {
    return _function_add_var(&fn->params, ty, VALUE_PARAM);
}

void var_print(FILE *restrict f, const struct value *var) {
    fprintf(f, "%c%u: ", value_sym(var), value_id(var));
    type_print(f, &var->ty);
}

void _var_list_free(struct value_list *vl) {
    while (vl->head) {
        struct value *head = vl->head;
        LL_REMOVE(*vl, head);
        VALUE_FREE(*head);
    }
}

void function_free(struct function *fn) {
    while (fn->bbs.head)
        bb_free(fn, fn->bbs.head);

    _var_list_free(&fn->params);
    _var_list_free(&fn->vars);

    free(fn);
}

void function_clear_scratchpad(struct function *f) {
    f->val.scratchpad.ptr = nullptr;
    LL_FOREACH(f->vars, var)
    var->scratchpad.ptr = nullptr;

    LL_FOREACH(f->params, param)
    param->scratchpad.ptr = nullptr;

    LL_FOREACH(f->bbs, bb) {
        bb->val.scratchpad.ptr = nullptr;
        LL_FOREACH(bb->instructions, instr)
        instr->val.scratchpad.ptr = nullptr;
    }
}

void function_print(FILE *restrict f, const struct function *fn) {
    fprintf(f, "func %%%s(", fn->name);
    LL_FOREACH(fn->params, it) {
        var_print(f, it);
        if (it != LL_TAIL(fn->params))
            fprintf(f, ", ");
    }
    fprintf(f, ") ");
    type_print(f, &fn->val.ty);
    fprintf(f, " {");

    LL_FOREACH(fn->vars, it) {
        fprintf(f, "\n    var ");
        var_print(f, it);
    }
    fprintf(f, "\n");

    LL_FOREACH(fn->bbs, it) {
        bb_print(f, it);
        fprintf(f, "\n");
    }
    fprintf(f, "}");
}
