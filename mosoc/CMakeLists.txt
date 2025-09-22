cmake_minimum_required(VERSION 4.0)
project(mosoc)

set(CMAKE_CXX_STANDARD 23)


set(HEADERS)
set(SOURCES)
file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

set(WINDOWS_FILES
)
set(UNIX_FILES
)

add_executable(mosoc ${SOURCES} ${SRC_FILES} ${HEADERS})
add_executable(Owari::Compiler ALIAS mosoc)

target_sources(mosoc
        PRIVATE
        $<$<PLATFORM_ID:Windows>:${WINDOWS_FILES}>
        $<$<PLATFORM_ID:Linux>:${UNIX_FILES}>
)
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src FILES ${SRC_FILES})
