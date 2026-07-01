#include "hashtable.h"

static uint64_t hash_function(const unsigned char* key) {
    uint64_t hash = 0;
    memcpy(&hash, key, sizeof(uint64_t));
    return hash;
}

HashSet* hashset_init() {
    HashSet* set = malloc(sizeof(HashSet));
    if(!set)
        return NULL;
    set->capacity = INITIAL_CAPACITY;
    set->count = 0;
    set->slots = calloc(INITIAL_CAPACITY, sizeof(HashNode));
    if(!set->slots) {
        free(set);
        return NULL;
    }
    return set;
}

static int hashset_resize(HashSet* set) {
    size_t new_capacity = set->capacity * 2;
    HashNode* new_slots = calloc(new_capacity, sizeof(HashNode));
    if(!new_slots)
        return -1;

    for(size_t i = 0; i < set->capacity; i++) {
        if(set->slots[i].is_occupied) {
            uint64_t hash = hash_function(set->slots[i].key);
            size_t index = hash % new_capacity;

            while(new_slots[index].is_occupied) {
                index = (index + 1) % new_capacity;
            }
            memcpy(new_slots[index].key, set->slots[i].key, SHA256_DIGEST_LENGTH);
            new_slots[index].is_occupied = 1;
        }
    }

    free(set->slots);
    set->slots = new_slots;
    set->capacity = new_capacity;
    return 0;
}

int hashset_add(HashSet* set, const unsigned char* key) {
    if((double)set->count / set->capacity >= CAPACITY_LIMIT) {
        if(hashset_resize(set) != 0)
            return -1;
    }

    uint64_t hash = hash_function(key);
    size_t index = hash % set->capacity;
    while(set->slots[index].is_occupied) {
        if(memcmp(set->slots[index].key, key, SHA256_DIGEST_LENGTH) == 0) {
            return 0;
        }
        index = (index + 1) % set->capacity;
    }
    memcpy(set->slots[index].key, key, SHA256_DIGEST_LENGTH);
    set->slots[index].is_occupied = 1;
    set->count++;
    return 1;
}

int hashset_find(HashSet* set, const unsigned char* key) {
    uint64_t hash = hash_function(key);
    size_t index = hash % set->capacity;
    size_t attempts = 0;

    while(set->slots[index].is_occupied && attempts < set->capacity) {
        if(memcmp(set->slots[index].key, key, SHA256_DIGEST_LENGTH) == 0) {
            return 1;
        }
        index = (index + 1) % set->capacity;
        attempts++;
    }
    return 0;
}

void hashset_free(HashSet* set) {
    if(set) {
        free(set->slots);
        free(set);
    }
}