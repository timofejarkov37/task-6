# Исполняемый файл приложения (тестов)
add_executable(hash_table_app
    src/main.c
)

# Приватные заголовки (если в app/src/ есть свои локальные хедеры)
target_include_directories(hash_table_app PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# Линкуем с нашей библиотекой хеш-таблицы
# Благодаря PUBLIC include в библиотеке, main.c автоматически найдет hash_table.h
target_link_libraries(hash_table_app PRIVATE hash_table_lib)