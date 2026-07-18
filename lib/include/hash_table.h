/*
Описание файла: Заголовочный файл библиотеки хеш-таблицы.

Ярков Тимофей Сергеевич
МК-101
*/

#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

typedef struct HashNode {
    char *key;              // Указатель на динамически выделенную строку-ключ
    size_t count;           // Количество вхождений данного ключа в тексте
    struct HashNode *next;  // Указатель на следующий узел в цепочке коллизий
} HashNode;

typedef struct {
    HashNode **buckets;     // Массив указателей на головы цепочек коллизий
    size_t capacity;        // Общее количество корзин (ячеек) в массиве
    size_t size;            // Текущее количество уникальных ключей в таблице
} HashTable;

// Создание новой хеш-таблицы с заданной начальной емкостью
HashTable *ht_create(size_t initial_capacity);

// Удаление хеш-таблицы и освобождение всей связанной памяти
void ht_destroy(HashTable *ht);

// Добавление ключа в таблицу или увеличение его счетчика, если он уже существует
// Возвращает 0 при успехе, -1 при ошибке выделения памяти
int ht_add(HashTable *ht, const char *key);

// Поиск узла по ключу, возвращает указатель на счетчик или NULL, если не найдено
size_t *ht_search(const HashTable *ht, const char *key);

// Удаление узла по ключу из хеш-таблицы
// Возвращает 0 при успехе, -1 если ключ не найден
int ht_remove(HashTable *ht, const char *key);

// Разбор текстового файла, извлечение слов и заполнение хеш-таблицы
// Возвращает 0 при успехе, -1 при ошибке открытия файла или нехватке памяти
int ht_parse_file(HashTable *ht, const char *filename);

// Вывод статистики хеш-таблицы в стандартный поток вывода
void ht_print_stats(const HashTable *ht);

#endif /* HASH_TABLE_H */