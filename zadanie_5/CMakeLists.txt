cmake_minimum_required(VERSION 3.12)
project(Variant_Zadanie5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(zadanie_5 main.cpp)

if(MSVC)
  target_compile_options(zadanie_5 PRIVATE /W4 /permissive- /utf-8)
else()
  target_compile_options(zadanie_5 PRIVATE -Wall -Wextra)
endif()
