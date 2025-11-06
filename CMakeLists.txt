cmake_minimum_required(VERSION 3.15)

project(WebUIBackendCpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(webui_backend
    main.cpp
    webui_app.cpp
    webui_app.h
)

# ---- WebUI include / library paths ----
# Nastav v CMake GUI nebo -D parametry:
#   -DWEBUI_INCLUDE_DIR=/path/to/webui/include
#   -DWEBUI_LIBRARY=/path/to/libwebui-2.a  (nebo webui-2-static.lib / webui-2.so / webui-2.dll)
# viz build příkazy v README. :contentReference[oaicite:12]{index=12}

set(WEBUI_INCLUDE_DIR "" CACHE PATH "Path to WebUI include directory (with webui.hpp and webui.h).")
set(WEBUI_LIBRARY     "" CACHE FILEPATH "Path to WebUI library (e.g. libwebui-2.a, libwebui-2.so, webui-2-static.lib, webui-2.lib).")

if (WEBUI_INCLUDE_DIR)
    target_include_directories(webui_backend PRIVATE "${WEBUI_INCLUDE_DIR}")
endif()

if (WEBUI_LIBRARY)
    target_link_libraries(webui_backend PRIVATE "${WEBUI_LIBRARY}")
endif()

# --- Platform-specific system libraries (from official docs) ---

if (WIN32)
    # Windows: README examples use ws2_32, user32, ole32, uuid, Advapi32, Shell32. :contentReference[oaicite:13]{index=13}
    target_link_libraries(webui_backend PRIVATE ws2_32 user32 ole32 uuid Advapi32 Shell32)
elseif (APPLE)
    # macOS: -lpthread -lm -framework Cocoa -framework WebKit :contentReference[oaicite:14]{index=14}
    find_library(COCOA_FRAMEWORK Cocoa)
    find_library(WEBKIT_FRAMEWORK WebKit)
    target_link_libraries(webui_backend PRIVATE pthread m "${COCOA_FRAMEWORK}" "${WEBKIT_FRAMEWORK}")
else()
    # Linux: -lpthread -lm -ldl :contentReference[oaicite:15]{index=15}
    target_link_libraries(webui_backend PRIVATE pthread m dl)
endif()
