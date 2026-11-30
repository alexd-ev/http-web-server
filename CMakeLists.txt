cmake_minimum_required(VERSION 3.10)
project(http_web_server VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(server
    src/main.c
    src/platform.c
    src/server.c
    src/http.c
)

target_include_directories(server PRIVATE include)

# Enable compiler warnings
if(MSVC)
    target_compile_options(server PRIVATE /W4)
else()
    target_compile_options(server PRIVATE -Wall -Wextra)
endif()

# Link Winsock on Windows
if(WIN32)
    target_link_libraries(server PRIVATE ws2_32)
endif()
