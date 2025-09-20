#ifndef RACCOON_INSTR_H
#define RACCOON_INSTR_H

#include <stdint.h>
#include <stdio.h>

#include "type.h"
#include "value.h"

enum InstrKind {
    INSTR_UNKNOWN,
    INSTR_IIMM,
    INSTR_LOAD,
    INSTR_STORE,
    INSTR_ADD,
    INSTR_SUB,
    INSTR_EQ,
    INSTR_NE,
    INSTR_PHI,
    INSTR_END,
};

#define MINSTR_OP(op) MInstr_Op_##op = __COUNTER__ << 3

enum MInstrOP {
    MINSTR_OP(UNKNOWN),

    MINSTR_OP(ADD),
    MINSTR_OP(SUB),
    MINSTR_OP(MOV),
    MINSTR_OP(CMOV),
    MINSTR_OP(CMPEQ),
    MINSTR_OP(CMPNE),
    MINSTR_OP(BR),

    MINSTR_OP(END),
};

#define TARGET_MASK 0b11
#define SRC_A_MASK (TARGET_MASK << 4)
#define SRC_B_MASK (TARGET_MASK << 2)

#define MINSTR(op, a, b, d) Minstr_##op##a##b##d = MInstr_Op_##op | (a) << 4 | (b) << 2 | (d)

#define r 0
#define m 1
#define i 3
#define x 3

enum MInstrKind {
    MINSTR_UNKOWN = INSTR_END,
    
    MINSTR(ADD, r, r, r),
    MINSTR(ADD, r, r, m),
    MINSTR(ADD, m, r, r),
    MINSTR(ADD, r, r, i),

    MINSTR(SUB, r, r, r),
    MINSTR(SUB, r, r, m),
    MINSTR(SUB, m, r, r),
    MINSTR(SUB, r, r, i),

    MINSTR(MOV, x, r, r),
    MINSTR(MOV, x, r, m),
    MINSTR(MOV, x, m, r),
    
    MINSTR(CMOV, m, r, r),
    MINSTR(CMOV, r, m, r),
    MINSTR(CMOV, r, r, r),

    MINSTR(CMPEQ, r, r, r),
    MINSTR(CMPNE, r, r, r),

    MINSTR(BR, x, x, i),
    MINSTR(BR, x, r, i),


    MINSTR_END,
};

#undef r
#undef m
#undef i
#undef x


struct basicblock;

struct instruction {
    struct value val;
    enum InstrKind kind;
    uint64_t imm;
    struct basicblock *bb;
};

struct instruction_list {
    struct instruction *head;
};

struct instruction instr_construct(struct type ty, enum InstrKind kind, uint64_t imm);

struct basicblock;
struct instruction *instr_free(struct basicblock *bb, struct instruction *instr);

void instr_print(FILE *restrict f, const struct instruction *instr);

struct type instr_typeof(struct instruction *__nonnull i);

#endif