cmake_minimum_required(VERSION 4.0)
project(editor)

set(CMAKE_CXX_STANDARD 23)

add_executable(editor src/main.cpp)
add_dependencies(editor Owari::Compiler)
target_link_libraries(editor PRIVATE Owari::Engine)





set_target_properties(editor PROPERTIES OUTPUT_NAME "owarieditor")
