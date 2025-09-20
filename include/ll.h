/// \file
/// \brief Generic linked list implementation
/// \copyright J. Rotman

#ifndef RACCOON_LL_H
#define RACCOON_LL_H

#include <stdlib.h>

/// @brief Generic linked list node
/// @details Elements of the linked list must contain a struct ll_node as the
/// first member
struct ll_node {
    struct ll_node *next, *prev;
};

/// @brief Generic linked list
/// @details A linked list must contain a member named head of type \ref ll_node
struct ll {
    struct ll_node *head;
};

#define LL_INIT(list) (list).head = nullptr

/// @brief Get the next node in a linked list
/// @param n Pointer to the current node
#define LL_NEXT(n) ((typeof((n)))((struct ll_node *)(n))->next)

/// @brief Get the previous node in a linked list
/// @param n Pointer to the current node
#define LL_PREV(n) ((typeof(n))((struct ll_node *)(n))->prev)

/// @brief Get the head of a linked list
/// @param list Linked list
#define LL_HEAD(list) (list).head

/// @brief Get the tail of a linked list
/// @param list Linked list
#define LL_TAIL(list) (LL_HEAD((list)) ? LL_PREV(LL_HEAD((list))) : nullptr)

#define LL_NODE_T(list) typeof_unqual(*(list).head)

/// @brief Iterate over a linked list
/// @param list Linked list
/// @param it name of the pointer to the current node
#define LL_FOREACH(list, it) _LL_FOREACH_IMPL(list, it, true)

#define _LL_FOREACH_IMPL(list, it, cond)                                       \
    for (LL_NODE_T(list) *_ll_head = LL_HEAD(list), *_ll_current = nullptr,    \
                         *_ll_next = nullptr;                                  \
         ; _ll_head = nullptr)                                                 \
        if (!_ll_head)                                                         \
            break;                                                             \
        else                                                                   \
            for (typeof(_ll_head) it = _ll_head;                               \
                 it && (_ll_next != LL_HEAD(list) || _ll_current != it) &&     \
                 ((_ll_current = (it = (_ll_next ? _ll_next : it)))) &&        \
                 (cond);                                                       \
                 _ll_next = it ? LL_NEXT(it) : nullptr)

/// @brief Append a node to the front of a linked list
/// @param list Linked list
/// @param n Pointer to the node to append
/// @details This is a wrapper around \ref ll_add_front that accepts generic
/// linked lists
#define LL_ADD_FRONT(list, n)                                                  \
    ll_add_front((struct ll *)&(list), (struct ll_node *)(n))

/// @brief Append a node to the back of a linked list
/// @param list Linked list
/// @param n Pointer to the node to append
/// @details This is a wrapper around \ref ll_add_back that accepts generic
/// linked lists
#define LL_ADD_BACK(list, n)                                                   \
    ll_add_back((struct ll *)&(list), (struct ll_node *)(n))

/// @brief Add a node after another node
/// @param after Pointer to the node to add after
/// @param n Pointer to the node to add
/// @details This is a wrapper around \ref ll_add_after that accepts generic
/// linked lists
/// @details The node after must be in a linked list
#define LL_ADD_AFTER(after, n)                                                 \
    ll_add_after((struct ll_node *)(after), (struct ll_node *)(n))

/// @brief Allocate memory for a new linked list node
/// @param list Linked list
#define LL_NEW_NODE(list) calloc(1, sizeof(typeof(*(list).head)))

/// @brief Remove a node from a linked list
/// @param list Linked list
/// @param n Pointer to the node to remove
/// @details This is a wrapper around \ref ll_remove that accepts generic linked
/// lists
#define LL_REMOVE(list, n)                                                     \
    ((typeof_unqual(n))ll_remove((struct ll *)&(list), (struct ll_node *)(n)))

/// @brief Free a linked list
/// @param list Linked list
/// @details This will free all nodes in the linked list, not the linked list
/// itself and not memory only accessible through the nodes
/// @details This is a wrapper around \ref ll_free that accepts generic linked
/// lists
#define LL_FREE(list) ll_free((struct ll *)&(list))

/// @brief Concatenate two linked lists
/// @param a Linked list a
/// @param b Linked list b
/// @details This is a wrapper around \ref ll_concat that accepts generic linked
/// lists
/// @details The linked list b will be empty after this operation
#define LL_CONCAT(a, b) ll_concat((struct ll *)&(a), (struct ll *)&(b))

/// @brief Add a node to the front of a linked list
void ll_add_front(struct ll *ll, struct ll_node *n);

/// @brief Add a node to the back of a linked list
void ll_add_back(struct ll *ll, struct ll_node *n);

/// @brief Add a node after another node
void ll_add_after(struct ll_node *after, struct ll_node *n);

/// @brief Concatenate two linked lists
void ll_concat(struct ll *a, struct ll *b);

/// @brief Remove a node from a linked list
struct ll_node *ll_remove(struct ll *ll, struct ll_node *n);

/// @brief Free a linked list
void ll_free(struct ll *ll);

#endif