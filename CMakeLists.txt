cmake_minimum_required(VERSION 3.22)
project(mnote CXX)

# The C++ port in cpp/ (the Android app in src/ is left as it was)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(WEB_SHELL_FILE "" CACHE FILEPATH "Shell file for the web build (optional)")

if(EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX .html)
endif()

set(NO_BUILD_TESTING ON CACHE BOOL "" FORCE)
set(NO_BUILD_DEMOS ON CACHE BOOL "" FORCE)
add_subdirectory(cpp/lib/matgui)

add_executable(mnote
    cpp/src/main.cpp
    cpp/src/noteview.cpp
    cpp/src/canvas.cpp
    cpp/src/filemanager.cpp
    )

target_link_libraries(mnote PRIVATE MatGui)

if(EMSCRIPTEN)
    target_compile_options(mnote PRIVATE -sUSE_SDL=2)
    target_link_options(mnote PRIVATE
        -sUSE_SDL=2
        -sALLOW_MEMORY_GROWTH=1
        -sMAX_WEBGL_VERSION=2
        )
    if(WEB_SHELL_FILE)
        target_link_options(mnote PRIVATE --shell-file ${WEB_SHELL_FILE})
    endif()
else()
    # MatGui is a shared library: find it next to the program
    set_target_properties(mnote PROPERTIES
        BUILD_RPATH "$<TARGET_FILE_DIR:MatGui>")
endif()
