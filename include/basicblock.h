#ifndef RACCOON_BASIC_BLOCK_H
#define RACCOON_BASIC_BLOCK_H

#include "instr.h"

enum TermKind {
    TERM_UNKNOWN,
    TERM_RET,
    TERM_BRANCH,
    TERM_END,
};

struct live_node {
    struct ll_node list;
    struct value *val;
};

struct live_list {
    struct live_node *head;
};

struct basicblock {
    struct value val;
    enum TermKind term;
    struct instruction_list instructions;
    struct live_list livein;
    struct live_list liveout;
    struct basicblock *idom;
};

struct basicblock_list {
    struct basicblock *head;
};

#define BB_FOREACH_INSTR(bb, it) LL_FOREACH ((bb).instructions, it)

#define BB_FOREACH_PRED_USE(bb, it)                                            \
    VALUE_FOREACH_USERS_USE (bb, it)                                           \
        if (it->val->kind == VALUE_BB)

#define BB_FOREACH_SUCC_USE(bb, it)                                            \
    VALUE_FOREACH_USES_USE (bb, it)                                            \
        if (it->val->kind == VALUE_BB)

struct basicblock basicblock_construct();

struct instruction *bb_add_instr(struct basicblock *bb, struct type ty,
                           enum InstrKind kind, uint64_t imm, bool insertFront);

struct instruction *bb_terminator_instr(struct basicblock *bb);

struct function;
void bb_free(struct function *fn, struct basicblock *bb);

bool livelist_contains(struct live_list *ll, struct value *v);

void bb_print(FILE *restrict f, const struct basicblock *bb);

#endif