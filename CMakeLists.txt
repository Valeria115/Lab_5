# cmake_minimum_required(VERSION 3.15)


# project(OOP_LAB4_META LANGUAGES CXX)


# set(CMAKE_CXX_STANDARD 20)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_CXX_EXTENSIONS OFF)


# add_compile_options(-Wall -Wextra -Werror=maybe-uninitialized)


# set(SOURCES
#     src/array.cpp
#     src/point.cpp
#     src/rectangle.cpp
#     src/square.cpp
#     src/trapezoid.cpp
# )


# include_directories(${CMAKE_SOURCE_DIR}/include)


# add_library(geometry_lib ${SOURCES})


# add_executable(mainApp
#     main.cpp
# )
# target_link_libraries(mainApp PRIVATE geometry_lib)


# include(FetchContent)

# FetchContent_Declare(
#     googletest
#     GIT_REPOSITORY https://github.com/google/googletest.git
#     GIT_TAG v1.15.0
#     TLS_VERIFY OFF
# )
# set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
# FetchContent_MakeAvailable(googletest)


# add_executable(runTests
#     test/tests.cpp
# )
# target_link_libraries(runTests PRIVATE geometry_lib gtest_main)

# enable_testing()
# add_test(NAME GeometryTests COMMAND runTests)
# set(CMAKE_CXX_STANDARD 20)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)

cmake_minimum_required(VERSION 3.15)

project(LAB_5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Werror=maybe-uninitialized)

# Основные исходные файлы
set(SOURCES
    src/blockMemory.cpp
    main.cpp
)

# Подключаем директорию с заголовочными файлами
include_directories(${CMAKE_SOURCE_DIR}/include)

# Создаем основное приложение
add_executable(mainApp ${SOURCES})

# Настройка Google Test для unit-тестов
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.0
    TLS_VERIFY OFF
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Создаем исполняемый файл для тестов
add_executable(runTests
    test/tests.cpp
    src/blockMemory.cpp  # Добавляем исходники для тестов
)

# Линкуем тесты с библиотеками
target_link_libraries(runTests PRIVATE gtest_main)
target_include_directories(runTests PRIVATE ${CMAKE_SOURCE_DIR}/include)

enable_testing()
add_test(NAME StackTests COMMAND runTests)

# Дополнительная цель для удобного запуска
add_custom_target(test-all
    COMMAND ./runTests
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running tests..."
)

#  ./mainApp and ./runTests подробный вывод: ctest -V