cmake_minimum_required(VERSION 3.20)

project(Example)

# файлы перечисляются либо через пустую строку, либо через пробел
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/File2.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/File3.cpp
)

set(HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/Header1.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Header2.hpp
)

# новая цель с названием аналогичным названию проекта
add_executable(${CMAKE_PROJECT_NAME} ${SOURCES} ${HEADERS})
set_property(TARGET ${CMAKE_PROJECT_NAME} PROPERTY CXX_STANDARD 20)
target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE -Wall -Wextra -Werror -Wpedantic)