cmake_minimum_required(VERSION 3.16)
project(ChatBBC LANGUAGES CXX)

add_executable(ChatBBC main.cpp)
target_compile_features(ChatBBC PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(ChatBBC PRIVATE /W4)
else()
    target_compile_options(ChatBBC PRIVATE -Wall -Wextra)
endif()
