#include "ptrmap.h"

#include <assert.h>

static inline
struct bucket *_find_bucket(struct ptrmap *map, const void *key) {
    return &map->buckets[((uintptr_t)key) % map->length];
}

static inline
struct ptrmap_entry *_find_in_bucket(struct bucket *b, const void *key) {
    LL_FOREACH (*b, it)
        if (it->key == key)
            return it;
    return nullptr;
}

struct ptrmap_entry *ptrmap_find(struct ptrmap *map, const void *key) {
    return _find_in_bucket(_find_bucket(map, key), key);
}

void ptrmap_insert(struct ptrmap *map, struct ptrmap_entry *value) {
    struct bucket *bucket = _find_bucket(map, value->key);
    assert(!_find_in_bucket(bucket, value->key) && "Key already in map");

    LL_ADD_FRONT(*bucket, value);
}