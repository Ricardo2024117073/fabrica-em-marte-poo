cmake_minimum_required(VERSION 3.23)
project(poo_2627 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ecra Ecra.cpp)
target_include_directories(ecra PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
if(MSVC)
    target_compile_options(ecra PUBLIC /W4 /WX)
else()
    target_compile_options(ecra PUBLIC -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(poo_2627 main.cpp)
target_link_libraries(poo_2627 PRIVATE ecra)

include(CTest)
if(BUILD_TESTING)
    add_executable(teste_ecra tests/teste_ecra.cpp)
    target_link_libraries(teste_ecra PRIVATE ecra)
    add_test(NAME ecra COMMAND teste_ecra)
endif()
