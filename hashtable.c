//
// Created by David Okocha on 03/05/2026.
//

#include "hashtable.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// malloc(size) — allocates memory, contents are garbage
// calloc(count, size) — allocates memory, zeros everything out

// You immediately set every field yourself.
// There's no moment where the garbage values in newNode could cause a bug — you overwrite them before anything reads them.
// calloc would be wasteful here.
// You'd zero out the memory and then immediately overwrite it anyway.
// Two writes where one is enough.

HashTable* ht_create(const int size)
{
    HashTable* ht = malloc(sizeof(HashTable));

    if (ht == NULL)
    {
        printf("Out of memory\n");
        return NULL;
    }

    ht->size = size;
    ht->count = 0;
    ht->buckets = calloc(size, sizeof(Entry*));

    if (ht->buckets == NULL)
    {
        printf("Out of memory\n");
        free(ht);
        return NULL;
    }

    return ht;
};

unsigned long ht_hash(const HashTable* ht, const char* key)
{
    unsigned long hash = 5381;
    int c;
    // change how the compiler interprets each byte when you do math on it
    const unsigned char* str = (unsigned char*)key;

    while ((c = *str++))
    {
        // hash * 33 + c — bit shift for speed
        hash = ((hash << 5) + hash) + c;
    }

    return hash % ht->size;
};

void ht_put(HashTable* ht, const char* key, int value)
{
    const unsigned long index = ht_hash(ht, key); // hash key to get bucket index

    Entry* current = ht->buckets[index];

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            current->value = value;
            return; // if key was found set the value and exit
        }
        current = current->next;
    }

    // if we get to this point, it means key wasn't found
    Entry* newEntry = malloc(sizeof(Entry));

    if (newEntry == NULL)
    {
        printf("Out of memory\n");
        return;
    }

    newEntry->key = strdup(key);
    if (newEntry->key == NULL)
    {
        free(newEntry);
        return;
    }

    newEntry->value = value;

    // Insert at front of chain — order is critical:
    //
    // Say bucket 3 has: ht->buckets[3] → ["apple" | 5 | next→NULL]
    // and newEntry is:  ["banana" | 7 | next→???]
    //
    // Line 1: newEntry->next = ht->buckets[index]
    //   → ["banana" | 7 | next→["apple" | 5 | next→NULL]]
    //   "apple" is still reachable — chain is connected
    //
    // Line 2: ht->buckets[index] = newEntry
    //   → ht->buckets[3] → ["banana" | 7 | next→["apple" | 5 | next→NULL]]
    //   "banana" is now the head
    //
    // WHY ORDER MATTERS — if line 2 runs first:
    //   ht->buckets[index] = newEntry        // bucket 3 points to newEntry
    //   ->next = ht->buckets[index]  // newEntry points to ITSELF — infinite loop
    //   "apple" is gone forever — memory leak

    newEntry->next = ht->buckets[index]; // new entry points to current head
    ht->buckets[index] = newEntry; // new entry becomes the new head
    ht->count++;
};

int ht_get(const HashTable* ht, const char* key)
{
    const unsigned long index = ht_hash(ht, key); // hash key to get bucket index

    const Entry* current = ht->buckets[index];

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            return current->value;
        }

        current = current->next;
    }

    return -1;
};

void ht_delete(HashTable* ht, const char* key)
{
    const unsigned long index = ht_hash(ht, key);

    if (ht->buckets[index] == NULL)
    {
        printf("Key not found\n");
        return;
    }

    // if it is the head
    if (strcmp(ht->buckets[index]->key, key) == 0)
    {
        Entry* entryToFree = ht->buckets[index];
        ht->buckets[index] = ht->buckets[index]->next;
        free(entryToFree->key);
        free(entryToFree);
        ht->count--;
        return;
    }

    // if it is in the middle
    Entry* previous = ht->buckets[index];
    Entry* current = ht->buckets[index]->next;

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            previous->next = current->next; // skip over current
            free(current->key);
            free(current);
            ht->count--;
            return;
        }

        current = current->next;
    }

    // if we get here, value is not found
    printf("Value not found\n");
}

void ht_free(HashTable* ht)
{
    for (int i = 0; i < ht->size; i++)
    {
        Entry* current = ht->buckets[i];
        while (current != NULL)
        {
            Entry* next = current->next;
            free(current->key);
            free(current);
            current = next;
        }
    }

    free(ht->buckets);
    free(ht);
}
