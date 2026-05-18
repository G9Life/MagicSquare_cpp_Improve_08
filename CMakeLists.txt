cmake_minimum_required(VERSION 3.16)

project(MagicSquare LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(magicsquare_entity
    src/entity/models/user.cpp
)

target_include_directories(magicsquare_entity
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

enable_testing()

add_executable(magicsquare_user_tests
    tests/entity/user_test.cpp
)

target_link_libraries(magicsquare_user_tests
    PRIVATE
        magicsquare_entity
)

add_test(
    NAME magicsquare_user_tests
    COMMAND magicsquare_user_tests
)
