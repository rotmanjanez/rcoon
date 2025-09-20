#include "instr.h"
#include "basicblock.h"

#include <assert.h>

struct type instr_typeof(struct instruction *__nonnull i) {
    if (i->kind == INSTR_EQ || i->kind == INSTR_NE)
        return int_type(1);
    return i->val.ty;
}

struct instruction instr_construct(struct type ty, enum InstrKind kind,
                             uint64_t imm) {
    return (struct instruction){value_construct(ty, VALUE_INSTR), kind, imm, nullptr};
}

struct instruction *instr_free(struct basicblock *bb, struct instruction *instr) {
    struct instruction *prev = LL_REMOVE(bb->instructions, instr);
    VALUE_FREE(*instr);
    return prev;
}

void instr_print(FILE *restrict f, const struct instruction *instr) {
    int kind = instr->kind;
    assert(kind > INSTR_UNKNOWN && kind < INSTR_END &&
           "Invalid instruction kind");

    static const char *names[] = {"UNKOWN", "iimm",   "load",   "store", "add",
                                  "sub",    "cmp eq", "cmp ne", "phi",   "END"};

    if (instr->kind != INSTR_STORE)
        fprintf(f, "%c%d := ", VALUE_SYM(*instr), VALUE_ID(*instr));

    fprintf(f, "%s ", names[kind]);

    value_print(f, (struct value *)instr, instr->kind == INSTR_PHI);

    if (instr->kind == INSTR_IIMM)
        fprintf(f, " %lld", instr->imm);
    else if (instr->imm ||
             (instr->val.uses.head &&
              LL_HEAD(instr->val.uses) == LL_TAIL(instr->val.uses) &&
              instr->kind == INSTR_STORE))
        fprintf(f, ", %lld", instr->imm);
}
