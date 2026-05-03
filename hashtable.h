//
// Created by David Okocha on 03/05/2026.
//

#ifndef HASH_TABLE_HASHTABLE_H
#define HASH_TABLE_HASHTABLE_H

typedef struct Entry
{
    char* key;
    int value;
    struct Entry* next;
} Entry;

typedef struct
{
    int count; // how many key-value pairs are stored. Goes up on put, down on delete.
    int size; // how many buckets exist. Set once at creation, never changes.
    Entry** buckets;
} HashTable;

HashTable* ht_create(int size);
unsigned long ht_hash(const HashTable* ht, const char* key);
void ht_put(HashTable* ht, const char* key, int value);
int ht_get(const HashTable* ht, const char* key);
void ht_delete(HashTable* ht, const char* key);
void ht_free(HashTable* ht);

#endif //HASH_TABLE_HASHTABLE_H
