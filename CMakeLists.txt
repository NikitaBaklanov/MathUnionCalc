cmake_minimum_required(VERSION 3.10)
project(SetCalculator)

set(CMAKE_CXX_STANDARD 17)

if(MSVC)
    add_compile_options("/MTd")
endif()

# Основное приложение
add_executable(set_calculator
    src/main.cpp
    src/Menu.cpp
    src/MathUnion.cpp
    src/Universum.cpp
)

# Тестовое приложение (теперь объединяем все тестовые файлы)
add_executable(test_app
    tests/test.cpp
    tests/universum_test.cpp
    tests/mathunion_test.cpp
    tests/menu_test.cpp
    tests/common_test_helpers.cpp
    tests/pch.cpp
    src/Menu.cpp
    src/MathUnion.cpp
    src/Universum.cpp
)

# GoogleTest через FetchContent
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

target_link_libraries(test_app gtest gtest_main)

# Цель для покрытия кода
add_custom_target(coverage_html
    COMMAND ${CMAKE_SOURCE_DIR}/run_coverage.bat
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Генерация отчета покрытия через batch-файл"
    DEPENDS test_app
)