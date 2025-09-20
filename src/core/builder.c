#include "builder.h"

struct value *__nullable builder_new_var(struct builder bldr, struct type ty) {
    return function_add_var(bldr.fn, ty);
}

static inline struct instruction *__nullable _builder_single_use(struct builder bldr,
    struct value *__nonnull v, enum InstrKind kind, uint64_t imm) {
    struct instruction *i = bb_add_instr(bldr.bb, v->ty, kind, imm, 0);
    if (!i)
        return nullptr;

    if (VALUE_ADD_USE(*i, *v)) {
        VALUE_FREE(*i);
        return nullptr;
    }

    return i;
}

struct instruction *__nullable builder_load(struct builder bldr, struct value *__nonnull v) {
    return _builder_single_use(bldr, v, INSTR_LOAD, 0);
}

struct instruction *__nullable builder_store_imm(struct builder bldr, struct value *__nonnull var,
                                           uint64_t imm) {
    return _builder_single_use(bldr, var, INSTR_STORE, imm);
}

struct instruction *__nullable builder_store_val(struct builder bldr, struct value *__nonnull var,
                                           struct instruction *__nonnull val) {
    struct instruction *i = builder_store_imm(bldr, var, 0);

    if (!i)
        return nullptr;

    if (VALUE_ADD_USE(*i, *val)) {
        VALUE_FREE(*i);
        return nullptr;
    }

    return i;
}

struct basicblock *__nullable builder_new_bb(struct builder bldr) {
    return function_add_bb(bldr.fn);
}

enum errval builder_ret(struct builder bldr, struct instruction *__nullable i) {
    bldr.bb->term = TERM_RET;

    if (i) {
        bldr.bb->val.ty = instr_typeof(i);
        return VALUE_ADD_USE(bldr.bb->val, *i);
    } else {
        bldr.bb->val.ty = void_type();
        return RCOON_SUCCESS;
    }
}

enum errval builder_jmp(struct basicblock *__nonnull from,
                   struct basicblock *__nonnull to) {
    from->val.ty = void_type();
    from->term = TERM_BRANCH;
    return VALUE_ADD_USE(*from, *to);
}

struct instruction *__nullable builder_binop_instr(struct builder bldr, enum InstrKind kind,
                                             struct instruction *__nonnull a,
                                             struct instruction *__nullable b,
                                             uint64_t imm) {
    struct instruction *i = bb_add_instr(bldr.bb, instr_typeof(a), kind, imm, 0);
    if (i) {
        if (VALUE_ADD_USE(*i, *a))
            goto error;

        if (b && VALUE_ADD_USE(*i, *b))
            goto error;
    }
    return i;

error:
    VALUE_FREE(*i);
    return nullptr;
}

enum errval builder_branch(struct instruction *__nonnull val,
                      struct basicblock *__nonnull from,
                      struct basicblock *__nonnull then,
                      struct basicblock *__nonnull otherwise) {
    from->term = TERM_BRANCH;
    from->val.ty = instr_typeof(val);

    enum errval err;
    if ((err = VALUE_ADD_USE(*from, *val)) != RCOON_SUCCESS) return err;

    if ((err = VALUE_ADD_USE(*from, *then)) != RCOON_SUCCESS) return err;

    if ((err = VALUE_ADD_USE(*from, *otherwise)) != RCOON_SUCCESS) return err;

    return RCOON_SUCCESS;
}

struct instruction *builder_phi_instr(struct builder bldr) {
    return bb_add_instr(bldr.bb, void_type(), INSTR_PHI, 0, 1);
}