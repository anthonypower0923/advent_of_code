
#include <stdlib.h>
#include <string.h>
#include "hashmap.h"

// djb2 hash function.
static size_t hash_key(const char *key, size_t capacity) {
    unsigned long hash = 5381;
    int c;

    while ((c = (unsigned char)*key++)) {
        hash = ((hash << 5) + hash) + c;
    }

    return hash % capacity;
}

// Duplicate a string.
static char *copy_string(const char *str) {
    size_t length = strlen(str) + 1;
    char *copy = malloc(length);

    if (copy == NULL) {
        return NULL;
    }

    memcpy(copy, str, length);
    return copy;
}

hashmap *hashmap_create(size_t capacity) {
    if (capacity == 0) {
        return NULL;
    }

    hashmap *map = malloc(sizeof(*map));

    if (map == NULL) {
        return NULL;
    }

    map->buckets = calloc(capacity, sizeof(hashmap_node *));

    if (map->buckets == NULL) {
        free(map);
        return NULL;
    }

    map->capacity = capacity;
    map->size = 0;

    return map;
}

int hashmap_insert(hashmap *map, instruction *value) {
    if (map == NULL || value == NULL ||
        value->instruction_key == NULL) {
        return 0;
    }

    const char *key = value->instruction_key;
    size_t index = hash_key(key, map->capacity);

    hashmap_node *current = map->buckets[index];

    // Check whether the key already exists.
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            // Replace the existing instruction.
            if (current->value != value) {
                free_instruction(current->value);
                current->value = value;
            }
            return 1;
        }

        current = current->next;
    }

    // Create a new node.
    hashmap_node *node = malloc(sizeof(*node));

    if (node == NULL) {
        return 0;
    }

    node->key = copy_string(key);

    if (node->key == NULL) {
        free(node);
        return 0;
    }

    node->value = value;

    // Insert at the beginning of the linked list.
    node->next = map->buckets[index];
    map->buckets[index] = node;

    map->size++;

    return 1;
}

instruction *hashmap_get(hashmap *map, const char *key) {
    if (map == NULL || key == NULL) {
        return NULL;
    }

    size_t index = hash_key(key, map->capacity);
    hashmap_node *current = map->buckets[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }

        current = current->next;
    }

    return NULL;
}

int hashmap_remove(hashmap *map, const char *key) {
    if (map == NULL || key == NULL) {
        return 0;
    }

    size_t index = hash_key(key, map->capacity);

    hashmap_node *current = map->buckets[index];
    hashmap_node *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {

            if (previous == NULL) {
                map->buckets[index] = current->next;
            } else {
                previous->next = current->next;
            }

            free(current->key);
            free_instruction(current->value);
            free(current);

            map->size--;

            return 1;
        }

        previous = current;
        current = current->next;
    }

    return 0;
}

void hashmap_free(hashmap *map) {
    if (map == NULL) {
        return;
    }

    for (size_t i = 0; i < map->capacity; i++) {
        hashmap_node *current = map->buckets[i];

        while (current != NULL) {
            hashmap_node *next = current->next;

            free(current->key);
            free_instruction(current->value);
            free(current);

            current = next;
        }
    }

    free(map->buckets);
    free(map);
}
