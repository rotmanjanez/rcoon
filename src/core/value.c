#include "value.h"
#include "ptrmap.h"

#include <stdlib.h>
#include <assert.h>

struct value value_construct(struct type ty, enum ValueKind kind) {
    return (struct value){
        {nullptr, nullptr}, {nullptr}, {nullptr}, ty, kind, {},
    };
}

enum errval value_add_use(struct value *user, struct value *uses,
                  struct use_node *after) {
    struct use_node *user_use = LL_NEW_NODE(user->uses);
    struct use_node *uses_use = LL_NEW_NODE(user->users);

    uses_use->reg = -1;
    user_use->reg = -1;

    if (!user_use || !uses_use) {
        free(user_use);
        free(uses_use);
        return RCOON_ERR_ALLOC_FAIL;
    }

    uses_use->val = uses;
    user_use->val = user;

    uses_use->sibling = user_use;
    user_use->sibling = uses_use;

    LL_ADD_BACK(uses->users, user_use);

    if (after)
        LL_ADD_AFTER(after, uses_use);
    else
        LL_ADD_BACK(user->uses, uses_use);

    return RCOON_SUCCESS;
}

struct use_node *
value_remove_uses_use(struct value *user, struct use_node *uses_use,
                      struct use_node **__nullable user_use_it) {
    struct use_node *prev;
    struct value *uses = uses_use->val;
    struct use_node *user_use = uses_use->sibling;

    prev = LL_REMOVE(user->uses, uses_use);

    if (user_use_it)
        *user_use_it = LL_REMOVE(uses->users, user_use);
    else
        LL_REMOVE(uses->users, user_use);

    free(uses_use);
    free(user_use);

    return prev;
}

void value_replace_users(struct value *instr, struct value *replacement) {
    VALUE_FOREACH_USERS_USE(*instr, user_use)
        user_use->sibling->val = replacement;

    LL_CONCAT(replacement->users, instr->users);
}

void value_free(struct value *val) {
    LL_FOREACH(val->users, it) {
        LL_REMOVE(it->val->uses, it->sibling);
        free(it->sibling);
    }

    LL_FOREACH(val->uses, it) {
        LL_REMOVE(it->val->users, it->sibling);
        free(it->sibling);
    }

    LL_FREE(val->uses);
    LL_FREE(val->users);
    free(val);
}

char value_sym(const struct value *v) {
    switch (v->kind) {
    case VALUE_BB:
    case VALUE_FN:
        return '%';
    case VALUE_INSTR:
    case VALUE_PARAM:
    case VALUE_VAR:
        return '$';
    }
    return '?';
}

struct ptr_int_map_entry {
    struct ptrmap_entry entry;
    int value;
};

int value_id(const struct value *v) {
    static struct ptrmap map = {64, {[63] = 0}};
    static int previd = 0;

    struct ptr_int_map_entry *entry = (struct ptr_int_map_entry *) ptrmap_find(&map, v);

    if (entry)
        return entry->value;

    entry = malloc(sizeof(struct ptr_int_map_entry));
    entry->entry.key = v;

    // TODO: (JaR) find better interface for id to fail so that allocation error can properly be handled
    assert(entry && "allocation failed");

    entry->value = previd + 1;

    ptrmap_insert(&map, (struct ptrmap_entry*)entry);

    return ++previd;
}

void value_print(FILE *restrict f, const struct value *v, bool pair) {
    if (v->ty.kind != TYPE_VOID) {
        type_print(f, &v->ty);
        fprintf(f, " ");
    }
    if (pair)
        fprintf(f, "{");

    const char *seps[] = {", ", ": "};
    int c = 0;
    const char *sep = "";

    VALUE_FOREACH_USES_USE(*v, use) {
        fprintf(f, "%s%c%d", sep, value_sym(use->val), value_id(use->val));
        if (pair)
            c = (c + 1) & 1;

        sep = seps[c];
        if (use->reg >= 0)
            fprintf(f, "(r%d)", use->reg);
    }

    if (pair)
        fprintf(f, "}");
}