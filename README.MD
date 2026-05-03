# Hash Table

A generic hash table implementation written in C from scratch, with a clean API, collision handling via chaining, and full manual memory management. No external libraries.

## What It Does

Maps string keys to integer values using a hash function. Handles collisions by chaining entries in a linked list at each bucket. Keys are deep-copied on insertion so the caller's memory is never relied upon.

## API

| Function | Description |
|---|---|
| `ht_create(size)` | Allocates and returns a new hash table with `size` buckets |
| `ht_put(ht, key, value)` | Inserts key-value pair, or updates value if key exists |
| `ht_get(ht, key)` | Returns value for key, or -1 if not found |
| `ht_delete(ht, key)` | Deletes entry with matching key |
| `ht_free(ht)` | Frees all entries, bucket array, and struct |

## How It Works

```
key → djb2 hash → % size → bucket index → walk chain → insert or update
```

- **djb2** hashing — `hash * 33 + c` via bit shift for speed, seeded at 5381
- **Collision chaining** — each bucket holds a linked list of entries that hashed to the same index
- **Deep key copy** — `strdup` copies each key into the entry's own heap allocation, freeing the caller from lifetime concerns
- **Load factor** — `count / size`. Keep below 0.7 for O(1) average performance

## Structs

```c
typedef struct Entry {
    char* key;           // heap-allocated via strdup
    int value;
    struct Entry* next;  // collision chain
} Entry;

typedef struct {
    int size;        // number of buckets — fixed at creation
    int count;       // number of entries stored
    Entry** buckets; // array of Entry* pointers
} HashTable;
```

## Free Order

```
for each bucket → walk chain → free key → free entry → free bucket array → free struct
```

Three separate allocations per entry: the entry itself, the key string (strdup), and the bucket slot. All must be freed in the correct order.