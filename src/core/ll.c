#include "ll.h"
#include "assert.h"

void ll_add_front(struct ll *ll, struct ll_node *n) {
    ll_add_back(ll, n);
    ll->head = n;
}

void ll_add_back(struct ll *ll, struct ll_node *n) {
    if (ll->head) {
        n->next = ll->head;
        n->prev = ll->head->prev;

        ll->head->prev->next = n;
        ll->head->prev = n;
    } else {
        ll->head = n->next = n->prev = n;
    }
}

void ll_add_after(struct ll_node *after, struct ll_node *n) {
    n->next = after->next;
    n->prev = after;

    n->next->prev = n;
    after->next = n;
}

struct ll_node *ll_remove(struct ll *ll, struct ll_node *n) {
#ifndef NDEBUG
    int valid = 0;
    LL_FOREACH(*ll, it)
    valid |= it == n;

    assert(valid && "Node not in linked list");
#endif
    n->prev->next = n->next;
    n->next->prev = n->prev;

    if (ll->head == n)
        ll->head = n->next;

    if (ll->head == n)
        return ll->head = nullptr;

    return n->prev;
}

void ll_concat(struct ll *a, struct ll *b) {
    if (!a->head) {
        a->head = b->head;
        b->head = nullptr;
    } else if (b->head) {
        struct ll_node *bhead = LL_HEAD(*b);
        struct ll_node *btail = LL_TAIL(*b);

        LL_TAIL(*b)->next = LL_HEAD(*a);
        LL_HEAD(*b)->prev = LL_TAIL(*a);

        LL_TAIL(*a)->next = bhead;
        LL_HEAD(*a)->prev = btail;


        b->head = nullptr;
    }
}

void ll_free(struct ll *ll) {
    if (!ll->head)
        return;
    ll->head->prev->next = nullptr;
    while (ll->head) {
        struct ll_node *next = ll->head->next;
        free(ll->head);
        ll->head = next;
    }
}