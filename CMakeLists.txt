cmake_minimum_required(VERSION 3.14)
project(DataStructuresOOP VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включение Google Test
find_package(GTest REQUIRED)

# Явно перечисляем все файлы
set(SOURCES
    Array.cpp
    ForwardList.cpp
    DoubleList.cpp
    Stack.cpp
    Queue.cpp
    FullBinaryTree.cpp
    main.cpp
    tests.cpp
)

set(HEADERS
    Array.h
    ForwardList.h
    DoubleList.h
    Stack.h
    Queue.h
    FullBinaryTree.h
)

message(STATUS "Building with sources: ${SOURCES}")
message(STATUS "Building with headers: ${HEADERS}")

# Основное приложение (без tests.cpp)
set(MAIN_SOURCES ${SOURCES})
list(REMOVE_ITEM MAIN_SOURCES tests.cpp)

add_executable(main_app ${MAIN_SOURCES} ${HEADERS})

# Тесты (без main.cpp)
set(TEST_SOURCES ${SOURCES})
list(REMOVE_ITEM TEST_SOURCES main.cpp)

add_executable(tests ${TEST_SOURCES} ${HEADERS})

# Подключаем Google Test к тестам
target_link_libraries(tests GTest::gtest GTest::gtest_main)

# Включение покрытия кода в Debug режиме
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(main_app PRIVATE --coverage)
    target_compile_options(tests PRIVATE --coverage)
    target_link_libraries(main_app gcov)
    target_link_libraries(tests gcov)
endif()

# Установка выходного каталога
set_target_properties(main_app tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Добавление цели для запуска тестов
add_custom_target(run_tests
    COMMAND ${CMAKE_BINARY_DIR}/bin/tests
    DEPENDS tests
    COMMENT "Running tests..."
)

# Скрипт для генерации отчета о покрытии
add_custom_target(coverage_report
    COMMAND lcov --capture --directory . --output-file coverage.info
    COMMAND lcov --remove coverage.info '/usr/*' --output-file coverage.info
    COMMAND genhtml coverage.info --output-directory coverage_report
    DEPENDS run_tests
    COMMENT "Generating coverage report..."
)

# Добавление цели для запуска основного приложения
add_custom_target(run_main
    COMMAND ${CMAKE_BINARY_DIR}/bin/main_app
    DEPENDS main_app
    COMMENT "Running main application..."
)
