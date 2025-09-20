#ifndef RACCOON_VALUE_H
#define RACCOON_VALUE_H

#include "errval.h"
#include "ll.h"
#include "type.h"

struct value;

/// @brief Node in a use list
/// @inherits ll_node
struct use_node {
    struct ll_node list;
    struct value *val;
    struct use_node *sibling;
    int reg;
};

struct use_list {
    struct use_node *head;
};

enum ValueKind {
    VALUE_UNKNOWN,
    VALUE_BB,
    VALUE_FN,
    VALUE_INSTR,
    VALUE_PARAM,
    VALUE_VAR,
    VALUE_END,
};

struct value {
    struct ll_node list;
    struct use_list uses;
    struct use_list users;
    struct type ty;
    enum ValueKind kind;
    union {
        uintptr_t u;
        struct value *ptr;
    } scratchpad;
};

#define VALUE_ADD_USE(user, uses)                                              \
    value_add_use((struct value *)&(user), (struct value *)&(uses), nullptr)

#define VALUE_ADD_USE_AFTER(user, uses, after)                                 \
    value_add_use((struct value *)&(user), (struct value *)&(uses),            \
                  (struct use_node *)after)

#define VALUE_REMOVE_USES(user, use, backref)                                  \
    value_remove_uses_use((struct value *)&(user), (struct use_node *)(use),   \
                          (struct use_node **)(backref))

#define VALUE_FREE(v) value_free((struct value *)&(v))

#define VALUE_FOREACH_USES_USE(v, it)                                          \
    LL_FOREACH (((struct value *)&(v))->uses, it)

#define VALUE_FOREACH_USERS_USE(v, it)                                         \
    LL_FOREACH (((struct value *)&(v))->users, it)

#define VALUE_REPLCAE_USERS(v, repl)                                           \
    value_replace_users((struct value *)&(v), (struct value *)&(repl))

#define VALUE_SYM(v) \
    value_sym((struct value *)&(v))

#define VALUE_ID(v) \
    value_id((struct value *)&(v))

struct value value_construct(struct type ty, enum ValueKind kind);

[[nodiscard]]
enum errval value_add_use(struct value *user, struct value *uses,
                     struct use_node *after);

struct use_node *value_remove_uses_use(struct value *user,
                                       struct use_node *user_use,
                                       struct use_node **user_use_it);

void value_replace_users(struct value *instr, struct value *replacement);

char value_sym(const struct value *v);

int value_id(const struct value *v);

void value_print(FILE *restrict f, const struct value *v, bool pair);

void value_free(struct value *val);

#endif