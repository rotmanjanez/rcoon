#ifndef RACCOON_BUILDER_H
#define RACCOON_BUILDER_H

#include "func.h"

struct builder {
    struct function *fn;
    struct basicblock *bb;
};

struct function *__nullable
builder_set_function(struct function *__nullable fn);

struct basicblock *__nullable builder_set_bb(struct builder bldr,struct basicblock *__nullable bb);

[[nodiscard]]
struct value *__nullable builder_new_var(struct builder bldr, struct type ty);

[[nodiscard]]
struct instruction *__nullable builder_load(struct builder bldr,struct value *__nonnull v);

[[nodiscard]]
struct instruction *__nullable builder_store_imm(struct builder bldr,struct value *__nonnull var,
                                           uint64_t imm);

[[nodiscard]]
struct instruction *__nullable builder_store_val(struct builder bldr,struct value *__nonnull var,
                                           struct instruction *__nonnull val);

[[nodiscard]]
struct basicblock *__nullable builder_new_bb(struct builder bldr);

[[nodiscard]]
enum errval builder_ret(struct builder bldr, struct instruction *__nullable i);

[[nodiscard]]
enum errval builder_jmp(struct basicblock *__nonnull from,
                struct basicblock *__nonnull to);

[[nodiscard]]
struct instruction *__nullable builder_binop_instr(struct builder bldr, enum InstrKind kind,
                                             struct instruction *__nonnull a,
                                             struct instruction *__nullable b,
                                             uint64_t imm);

[[nodiscard]]
enum errval builder_branch(struct instruction *__nonnull val,
                   struct basicblock *__nonnull from,
                   struct basicblock *__nonnull then,
                   struct basicblock *__nonnull otherwise);

[[nodiscard]]
struct instruction *__nullable builder_phi_instr(struct builder bldr);

#endif