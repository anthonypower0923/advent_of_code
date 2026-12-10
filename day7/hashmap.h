
#ifndef HASHMAP_H
#define HASHMAP_H

#include <stddef.h>
#include "instruction.h"

typedef struct hashmap_node {
    char *key;
    instruction *value;
    struct hashmap_node *next;
} hashmap_node;

typedef struct hashmap {
    hashmap_node **buckets;
    size_t capacity;
    size_t size;
} hashmap;

// Create a hashmap with the specified bucket capacity.
hashmap *hashmap_create(size_t capacity);

// Insert an instruction using its key.
// Returns 1 on success, 0 on failure.
// Takes ownership of value on success.
int hashmap_insert(hashmap *map, instruction *value);

// Retrieve an instruction using its key.
// Returns NULL if the key does not exist.
instruction *hashmap_get(hashmap *map, const char *key);

// Remove an instruction using its key.
// Returns 1 if removed, 0 if not found.
int hashmap_remove(hashmap *map, const char *key);

// Free the hashmap and all stored instructions.
void hashmap_free(hashmap *map);

#endif
