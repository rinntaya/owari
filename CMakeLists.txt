cmake_minimum_required(VERSION 4.0)
project(OwariAishite)

set(CMAKE_CXX_STANDARD 23)

if (MSVC)
    add_compile_options(/utf-8)
endif()


set(TARGET "sandbox")
#set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/${TARGET})  # .lib / .a
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/${TARGET})   # .so  / .dylib
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/${TARGET})   # .exe / .dll


add_subdirectory(core)
add_subdirectory(mosoc)
add_subdirectory(editor)
add_subdirectory(sandapp)


# I use static CRT now
#if (MSVC)
#    # Debug -> /MDd, Release -> /MD
#    set_property(TARGET Engine PROPERTY
#            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
#    set_property(TARGET Sandbox PROPERTY
#            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
#endif()
