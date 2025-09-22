cmake_minimum_required(VERSION 3.28)
project(sandbox)




add_executable(sandbox
        src/main.cpp
        icon.rc
)
target_link_libraries(sandbox PRIVATE Owari::Engine)