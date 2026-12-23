// Compact hashmap implementation as seen in https://xnacly.me/posts/2024/c-hash-map/
#pragma once
#include <hash.h>
#include <assert.h>
#include <string.h>

using namespace LaMancha::Utils;

template <typename T>
struct Map
{ 
    size_t size; 
    size_t cap; // Must be a power of two
    const char **keys;
    T *buckets; 
    
    void put(const char *str, T value) { 
        assert(str != nullptr);
        if(size >= cap) { return; }
        
        size_t idx = hash(str) & (cap - 1);
        
        // Linear probe until empty slot or the existing key
        while (keys[idx] != nullptr) {
            if (strcmp(keys[idx], str) == 0) {
                buckets[idx] = value;
                return;
            }
            idx = (idx + 1) & (cap - 1); // Wrap around (cap must be power of 2)
        }

        keys[idx] = str;
        buckets[idx] = value;
        size++;
    };
    
    T get(const char *str) { 
        assert(str != nullptr);

        size_t idx = hash(str) & (cap - 1);

        // Linear probe until empty slot or the existing key
        while (keys[idx] != nullptr) {
            if (strcmp(keys[idx], str) == 0) {
                return buckets[idx];
            }
            idx = (idx + 1) & (cap - 1); // Wrap around (cap must be power of 2)
        }
        
        return T{};
    };
};

template <typename T>
Map<T> init(size_t cap) {
    Map<T> m = {0,cap};

    // calloc for nullptr initialization
    m.keys = (const char**)calloc(m.cap, sizeof(const char*)); 
    m.buckets = (T*)malloc(sizeof(T)*m.cap);
    
    assert(m.buckets != NULL);
    return m;
};