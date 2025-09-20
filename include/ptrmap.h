#ifndef RACCOON_PTRMAP_H
#define RACCOON_PTRMAP_H

#include "ll.h"
#include "errval.h"

struct ptrmap_entry {
    struct ll_node list;
    const void *key;
};

struct bucket {
    struct ptrmap_entry *head;
};

struct ptrmap {
    unsigned length;
    struct bucket buckets[];
};

static inline
struct ptrmap *construct_ptrmap(unsigned length) {
    struct ptrmap *map = calloc(1, sizeof(unsigned) + length * sizeof(struct bucket));
    
    if (map)
        map->length = length;
    
    return map;
}

struct ptrmap_entry *ptrmap_find(struct ptrmap *map, const void *key);

void ptrmap_insert(struct ptrmap *map, struct ptrmap_entry *value);

#endif