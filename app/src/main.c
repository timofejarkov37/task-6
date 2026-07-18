/*
Описание файла: Основная программа. Демонстрирует работу библиотеки хеш-таблицы.

Ярков Тимофей Сергеевич
МК-101
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <locale.h>
#include "hash_table.h"

static int tests_passed = 0;
static int tests_failed = 0;

static void check(const char *name, int condition) {
    if (condition) {
        printf("  [OK] %s\n", name);
        tests_passed++;
    } else {
        printf("  [FAIL] %s\n", name);
        tests_failed++;
    }
}

/* Тест: создание таблицы с корректной ёмкостью и освобождение памяти */
static void test_create_destroy(void) {
    printf("\n-- Создание и удаление таблицы --\n");

    HashTable *ht = ht_create(16);
    check("ht_create возвращает не NULL", ht != NULL);
    if (ht) {
        check("начальный size == 0", ht->size == 0);
        check("начальная capacity == 16", ht->capacity == 16);
        ht_destroy(ht);
    }

    check("ht_create(0) возвращает NULL", ht_create(0) == NULL);
    ht_destroy(NULL); /* не должно падать */
    check("ht_destroy(NULL) не падает", 1);
}

/* Тест: добавление узлов и поиск по ключу; проверка счётчика вхождений */
static void test_add_and_search(void) {
    printf("\n-- Добавление и поиск --\n");

    HashTable *ht = ht_create(16);

    check("поиск в пустой таблице возвращает NULL", ht_search(ht, "hello") == NULL);

    ht_add(ht, "hello");
    size_t *c = ht_search(ht, "hello");
    check("добавленное слово находится", c != NULL);
    check("счётчик после первого добавления == 1", c != NULL && *c == 1);

    ht_add(ht, "hello");
    ht_add(ht, "hello");
    c = ht_search(ht, "hello");
    check("счётчик после трёх добавлений == 3", c != NULL && *c == 3);

    ht_add(ht, "world");
    check("второе слово находится", ht_search(ht, "world") != NULL);
    check("size == 2 после двух уникальных слов", ht->size == 2);

    check("несуществующее слово не находится", ht_search(ht, "missing") == NULL);

    ht_destroy(ht);
}

/* Тест: удаление узла по ключу; проверка корректности цепочки после удаления */
static void test_remove(void) {
    printf("\n-- Удаление --\n");

    HashTable *ht = ht_create(16);
    ht_add(ht, "apple");
    ht_add(ht, "banana");
    ht_add(ht, "cherry");

    check("удаление существующего слова возвращает 0", ht_remove(ht, "banana") == 0);
    check("удалённое слово не находится", ht_search(ht, "banana") == NULL);
    check("size уменьшился до 2", ht->size == 2);
    check("остальные слова на месте", ht_search(ht, "apple") != NULL && ht_search(ht, "cherry") != NULL);

    check("удаление несуществующего слова возвращает -1", ht_remove(ht, "missing") == -1);
    check("повторное удаление возвращает -1", ht_remove(ht, "banana") == -1);

    ht_destroy(ht);
}

/* Тест: перестроение таблицы при превышении коэффициента загрузки */
static void test_rebuild(void) {
    printf("\n-- Перестроение таблицы --\n");

    HashTable *ht = ht_create(4);
    size_t cap_before = ht->capacity;

    /* Добавляем слова до превышения load factor 0.75 */
    const char *words[] = {"one", "two", "three", "four", "five", "six", "seven", "eight"};
    for (size_t i = 0; i < 8; i++)
        ht_add(ht, words[i]);

    check("capacity увеличилась после перестроения", ht->capacity > cap_before);
    check("все слова доступны после перестроения", 
        ht_search(ht, "one")   != NULL &&
        ht_search(ht, "four")  != NULL &&
        ht_search(ht, "eight") != NULL);
    check("size корректен после перестроения", ht->size == 8);

    ht_destroy(ht);
}

/* Тест: передача NULL в публичные функции не вызывает падения программы */
static void test_null_safety(void) {
    printf("\n-- Безопасность NULL-указателей --\n");

    check("ht_add(NULL, key) возвращает -1",    ht_add(NULL, "x") == -1);
    check("ht_search(NULL, key) возвращает NULL", ht_search(NULL, "x") == NULL);
    check("ht_remove(NULL, key) возвращает -1", ht_remove(NULL, "x") == -1);
    check("ht_parse_file(NULL, ...) возвращает -1", ht_parse_file(NULL, "f") == -1);

    HashTable *ht = ht_create(16);
    check("ht_add(ht, NULL) возвращает -1",    ht_add(ht, NULL) == -1);
    check("ht_search(ht, NULL) возвращает NULL", ht_search(ht, NULL) == NULL);
    check("ht_remove(ht, NULL) возвращает -1", ht_remove(ht, NULL) == -1);
    check("ht_parse_file(ht, NULL) возвращает -1", ht_parse_file(ht, NULL) == -1);
    ht_destroy(ht);
}

/* Тест: ключи хранятся в нижнем регистре; поиск работает после приведения запроса */
static void test_case_insensitive_search(void) {
    printf("\n-- Регистронезависимость поиска --\n");

    HashTable *ht = ht_create(16);
    ht_add(ht, "hello"); /* в таблице ключи всегда в нижнем регистре */

    const char *input = "Hello";
    char *lower = strdup(input);
    for (size_t i = 0; lower[i]; i++)
        lower[i] = (char)tolower((unsigned char)lower[i]);

    check("поиск 'Hello' после приведения к нижнему регистру находит 'hello'",
        ht_search(ht, lower) != NULL);
    free(lower);

    /* ht_parse_file нормализует слова в нижний регистр при добавлении;
       прямой ht_add этого не делает — это ответственность вызывающего кода */
    ht_add(ht, "world");
    ht_add(ht, "world");
    size_t *c = ht_search(ht, "world");
    check("повторное добавление того же ключа увеличивает счётчик",
        c != NULL && *c == 2);

    check("'hello' и 'world' — разные ключи, size == 2", ht->size == 2);

    ht_destroy(ht);
}

/* Тест: разбор файла с миллионами слов; проверка производительности */
static void test_large_file(const char *filename) {
    printf("\n-- Тест на большом файле (%s) --\n", filename);

    HashTable *ht = ht_create(1024);
    if (!ht) {
        printf("  [SKIP] не удалось создать таблицу\n");
        return;
    }

    clock_t start = clock();
    int result = ht_parse_file(ht, filename);
    clock_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;

    check("файл успешно разобран", result == 0);
    check("таблица содержит уникальные слова", result == 0 && ht->size > 0);
    if (result == 0) {
        printf("  Уникальных слов: %zu\n", ht->size);
    } else {
        printf("  [WARN] ht_parse_file вернул ошибку — проверьте путь к файлу\n");
    }
    printf("  Время разбора: %.3f сек\n", elapsed);
    ht_print_stats(ht);

    ht_destroy(ht);
}

int main(int argc, char *argv[]) {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    printf("=== Тесты хеш-таблицы ===\n");

    test_create_destroy();
    test_add_and_search();
    test_remove();
    test_rebuild();
    test_null_safety();
    test_case_insensitive_search();

    if (argc >= 2)
        test_large_file(argv[1]);
    else
        printf("\n[INFO] Для теста на большом файле передайте путь к файлу аргументом.\n");

    printf("\n=== Результат: %d passed, %d failed ===\n", tests_passed, tests_failed);
    return tests_failed > 0 ? 1 : 0;
}