# Библиотека хеш-таблицы
add_library(hash_table_lib
    src/hash_table.c
)

# Публичные заголовки (доступны тем, кто линкуется с библиотекой)
target_include_directories(hash_table_lib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Имя выходного файла (будет hash_table.dll / libhash_table.a)
set_target_properties(hash_table_lib PROPERTIES OUTPUT_NAME hash_table)

# Убираем приставку "lib" для Windows (будет hash_table.dll, а не libhash_table.dll)
set_target_properties(hash_table_lib PROPERTIES PREFIX "")

target_compile_definitions(hash_table_lib PRIVATE _GNU_SOURCE)