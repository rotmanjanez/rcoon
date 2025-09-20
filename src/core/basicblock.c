#include "basicblock.h"
#include "func.h"
#include "value.h"

#include <assert.h>

struct basicblock basicblock_construct() {
    return (struct basicblock){value_construct(void_type(), VALUE_BB),
                               TERM_UNKNOWN,
                               {nullptr},
                               {nullptr},
                               {nullptr},
                               nullptr};
}

struct instruction *bb_add_instr(struct basicblock *bb, struct type ty,
                                 enum InstrKind kind, uint64_t imm,
                                 bool insertFront) {
    struct instruction *instr = LL_NEW_NODE(bb->instructions);
    if (instr) {
        *instr = instr_construct(ty, kind, imm);
        instr->bb = bb;
        if (insertFront)
            LL_ADD_FRONT(bb->instructions, instr);
        else
            LL_ADD_BACK(bb->instructions, instr);
    }
    return instr;
}

void bb_free(struct function *fn, struct basicblock *bb) {
    LL_REMOVE(fn->bbs, bb);

    LL_FREE(bb->livein);
    LL_FREE(bb->liveout);

    while (bb->instructions.head)
        instr_free(bb, bb->instructions.head);

    VALUE_FREE(*bb);
}

bool livelist_contains(struct live_list *ll, struct value *v) {
    LL_FOREACH (*ll, live)
        if (live->val == v)
            return true;

    return false;
}

void bb_print_lives(FILE *restrict f, const struct live_list *ll) {
    if (LL_HEAD(*ll))
        fprintf(f, "; live: {");

    LL_FOREACH (*ll, live) {
        fprintf(f, "%c%d", value_sym(live->val), value_id(live->val));
        if (live->list.next != (struct ll_node *)LL_HEAD(*ll))
            fprintf(f, ", ");
    }

    if (LL_HEAD(*ll))
        fprintf(f, "}\n    ");
}

void bb_print(FILE *restrict f, const struct basicblock *bb) {
    int kind = bb->term;
    assert(kind > TERM_UNKNOWN && kind < TERM_END && "Invalid terminator kind");

    fprintf(f, "%c%u:                             ", VALUE_SYM(*bb),
            VALUE_ID(*bb));

    char sep = ';';
    VALUE_FOREACH_USERS_USE (bb->val, it) {
        fprintf(f, "%c %c%u", sep, value_sym(it->val), value_id(it->val));
        sep = ',';
    }
    fprintf(f, "\n    ");

    if (bb->idom)
        fprintf(f, "; idom %%%u\n    ", VALUE_ID(*bb->idom));

    bb_print_lives(f, &bb->livein);

    BB_FOREACH_INSTR (*bb, it) {
        instr_print(f, it);
        fprintf(f, "\n    ");
    }

    const char *names[] = {"UNKOWN", "ret", "br", "END"};
    fprintf(f, "%s ", names[kind]);

    value_print(f, &bb->val, false);

    fprintf(f, "\n    ");
    bb_print_lives(f, &bb->liveout);
}