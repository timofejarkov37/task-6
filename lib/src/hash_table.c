/*
Описание файла: Реализация функций хеш-таблицы с разрешением коллизий цепочками.
Ярков Тимофей Сергеевич
МК-101
*/
#define _POSIX_C_SOURCE 200809L
#include "hash_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LOAD_FACTOR_THRESHOLD 0.75
#define MAX_WORD_LEN 255

/* Внутренняя хеш-функция (алгоритм djb2) */
static size_t hash_function(const char *str) {
    size_t hash = 5381;
    unsigned char c;
    while ((c = (unsigned char)*str++) != '\0') {
        hash = ((hash << 5) + hash) + c;
    }
    return hash;
}

/* Создание новой хеш-таблицы с заданной начальной емкостью */
HashTable *ht_create(size_t initial_capacity) {
    if (initial_capacity == 0) return NULL;
    HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
    if (!ht) return NULL;
    ht->capacity = initial_capacity;
    ht->size = 0;
    ht->buckets = (HashNode **)calloc(initial_capacity, sizeof(HashNode *));
    if (!ht->buckets) {
        free(ht);
        return NULL;
    }
    return ht;
}

/* Удаление хеш-таблицы и освобождение всей связанной памяти */
void ht_destroy(HashTable *ht) {
    if (!ht) return;
    for (size_t i = 0; i < ht->capacity; i++) {
        HashNode *current = ht->buckets[i];
        while (current) {
            HashNode *temp = current;
            current = current->next;
            free(temp->key);
            free(temp);
        }
    }
    free(ht->buckets);
    free(ht);
}
