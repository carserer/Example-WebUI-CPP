cmake_minimum_required(VERSION 3.15)
project(WebUI_CPP CXX)

set(CMAKE_CXX_STANDARD 20)

# -----------------------------------------
# 🔹 CPM downloads
# -----------------------------------------
file(
    DOWNLOAD
    https://github.com/cpm-cmake/CPM.cmake/releases/latest/download/get_cpm.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake
)
include(${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake)

# WebUI via CPM
CPMAddPackage(
    NAME webui
    GITHUB_REPOSITORY webui-dev/webui
    GIT_TAG main
)

# JSON via CPM
CPMAddPackage(
    NAME json
    GITHUB_REPOSITORY nlohmann/json
    GIT_TAG v3.12.0
)

# -----------------------------------------
# 🔹 VFS – embed UI folder into vfs.h
# -----------------------------------------
set(FRONTEND_DIR "${CMAKE_SOURCE_DIR}/ui")
file(GLOB_RECURSE FRONTEND_FILES CONFIGURE_DEPENDS "${FRONTEND_DIR}/*") # Check UI folder for changes
set(VFS_HEADER "${CMAKE_BINARY_DIR}/vfs.h")
set(VFS_SCRIPT "${webui_SOURCE_DIR}/examples/C++/virtual_file_system/vfs.py")

add_custom_command(
    OUTPUT ${VFS_HEADER}
    COMMAND ${CMAKE_COMMAND} -E echo "Generating VFS header..."
    COMMAND ${CMAKE_COMMAND} -E env python3 ${VFS_SCRIPT} ${FRONTEND_DIR} ${VFS_HEADER}
    DEPENDS ${FRONTEND_FILES} ${VFS_SCRIPT}
    COMMENT "Running vfs.py to embed frontend files into vfs.h"
)

add_custom_target(generate_vfs DEPENDS ${VFS_HEADER})

# -----------------------------------------
# 🔹 Add main executable
# -----------------------------------------

# Move compiled binary to root
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/../)

set(PROGRAM_SRC
    src/main.cpp
    src/app.cpp
)

if(WIN32)
    add_executable(main.out WIN32 ${PROGRAM_SRC})
else()
    add_executable(main.out ${PROGRAM_SRC})
endif()

add_dependencies(main.out generate_vfs)

# Include headers
set(HEADERS_DIR "${CMAKE_SOURCE_DIR}/include")
target_include_directories(main.out PRIVATE
    ${HEADERS_DIR}
    ${CMAKE_BINARY_DIR} # for generated vfs.h
)

# Link WebUI and Json
target_link_libraries(main.out PRIVATE
    webui
    nlohmann_json
)

# Platform-specific system libs
if(WIN32)
    target_link_libraries(main.out PRIVATE
        ws2_32
        ole32
        user32
        shell32
    )
    target_link_options(main.out PRIVATE
        -static
        -static-libgcc
        -static-libstdc++
    )
elseif(APPLE)
    find_library(COCOA_LIBRARY Cocoa REQUIRED)
    find_library(WEBKIT_LIBRARY WebKit REQUIRED)
    target_link_libraries(main.out PRIVATE ${COCOA_LIBRARY} ${WEBKIT_LIBRARY})
else()
    target_link_libraries(main.out PRIVATE pthread dl m)
endif()