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

/* Перестроение таблицы при превышении коэффициента загрузки */
static int ht_rebuild(HashTable *ht) {
    if (ht->capacity > (size_t)-1 / 2) return -1;
    size_t new_capacity = ht->capacity * 2;
    HashNode **new_buckets = (HashNode **)calloc(new_capacity, sizeof(HashNode *));
    if (!new_buckets) return -1;
    for (size_t i = 0; i < ht->capacity; i++) {
        HashNode *current = ht->buckets[i];
        while (current) {
            HashNode *next = current->next;
            size_t hash = hash_function(current->key) % new_capacity;
            current->next = new_buckets[hash];
            new_buckets[hash] = current;
            current = next;
        }
    }
    free(ht->buckets);
    ht->buckets = new_buckets;
    ht->capacity = new_capacity;
    return 0;
}

/* Добавление ключа или увеличение счетчика */
int ht_add(HashTable *ht, const char *key) {
    if (!ht || !key) return -1;
    if (ht->capacity == 0) return -1;

    size_t hash = hash_function(key) % ht->capacity;
    HashNode *current = ht->buckets[hash];
    while (current) {
        if (strcmp(current->key, key) == 0) {
            current->count++;
            return 0;
        }
        current = current->next;
    }

    if ((double)ht->size / ht->capacity > LOAD_FACTOR_THRESHOLD) {
        if (ht_rebuild(ht) != 0) return -1;
        hash = hash_function(key) % ht->capacity;
    }

    HashNode *new_node = (HashNode *)malloc(sizeof(HashNode));
    if (!new_node) return -1;

    new_node->key = strdup(key);
    if (!new_node->key) {
        free(new_node);
        return -1;
    }

    new_node->count = 1;
    new_node->next = ht->buckets[hash];
    ht->buckets[hash] = new_node;
    ht->size++;
    return 0;
}

/* Поиск узла по ключу. Возвращает указатель на счетчик или NULL, если не найдено */
size_t *ht_search(const HashTable *ht, const char *key) {
    if (!ht || !key || ht->capacity == 0) return NULL;
    size_t hash = hash_function(key) % ht->capacity;
    HashNode *current = ht->buckets[hash];
    while (current) {
        if (strcmp(current->key, key) == 0) {
            return &(current->count);
        }
        current = current->next;
    }
    return NULL;
}

/* Удаление узла по ключу; возвращает 0 при успехе, -1 если ключ не найден */
int ht_remove(HashTable *ht, const char *key) {
    if (!ht || !key || ht->capacity == 0) return -1;
    size_t hash = hash_function(key) % ht->capacity;
    HashNode *current = ht->buckets[hash];
    HashNode *prev = NULL;
    while (current) {
        if (strcmp(current->key, key) == 0) {
            if (prev) {
                prev->next = current->next;
            } else {
                ht->buckets[hash] = current->next;
            }
            free(current->key);
            free(current);
            ht->size--;
            return 0;
        }
        prev = current;
        current = current->next;
    }
    return -1;
}

/* Разбор текстового файла по словам (посимвольное чтение через fgetc) */
int ht_parse_file(HashTable *ht, const char *filename) {
    if (!ht || !filename) return -1;

    FILE *file = fopen(filename, "r");
    if (!file) return -1;

    char word[MAX_WORD_LEN + 1]; 
    size_t word_len = 0;
    int c;
    int result = 0;

    while ((c = fgetc(file)) != EOF) {
        if (isalpha((unsigned char)c)) {
            if (word_len < MAX_WORD_LEN) {
                word[word_len++] = (char)tolower((unsigned char)c);
            } else {
                word_len = MAX_WORD_LEN + 1;
            }
        } else {
            if (word_len > 0 && word_len <= MAX_WORD_LEN) {
                word[word_len] = '\0';
                if (ht_add(ht, word) != 0) {
                    result = -1;
                    break;
                }
            }
            word_len = 0;
        }
    }
    if (word_len > 0 && word_len <= MAX_WORD_LEN && result == 0) {
        word[word_len] = '\0';
        if (ht_add(ht, word) != 0)
            result = -1;
    }

    fclose(file);
    return result;
}

/* Вывод статистики хеш-таблицы в стандартный поток вывода */
void ht_print_stats(const HashTable *ht) {
    if (!ht) return;
    printf("Hash Table Stats:\n");
    printf("  Capacity: %zu\n", ht->capacity);
    printf("  Size (unique words): %zu\n", ht->size);
    if (ht->capacity > 0)
        printf("  Load Factor: %.2f\n", (double)ht->size / ht->capacity);
    else
        printf("  Load Factor: N/A\n");
}