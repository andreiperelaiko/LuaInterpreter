cmake_minimum_required(VERSION 3.16)
project(LuaInterpreter)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/Tokenizer.cpp
    src/parser.cpp
    src/main.cpp
)

set(HEADERS
    src/Tokenizer.h
    src/parser.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src)