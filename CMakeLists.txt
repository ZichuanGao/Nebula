cmake_minimum_required(VERSION 3.16)
project(Nebula LANGUAGES CXX)

# C++ standard and compile database
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options & warnings as an interface target so every target inherits them
add_library(nebula_options INTERFACE)
if (MSVC)
  target_compile_options(nebula_options INTERFACE /W4 /permissive-)
else()
  target_compile_options(nebula_options INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Enable sanitizers in Debug builds (clang/gcc)
add_library(nebula_sanitizers INTERFACE)
if (NOT MSVC)
  target_compile_options(nebula_sanitizers INTERFACE "$<$<CONFIG:Debug>:-fsanitize=address,undefined>")
  target_link_options(nebula_sanitizers INTERFACE "$<$<CONFIG:Debug>:-fsanitize=address,undefined>")
endif()

# Common library from src/*.cpp; headers under include/
file(GLOB_RECURSE COMMON_SRC CONFIGURE_DEPENDS src/*.cpp)
add_library(nebula_core STATIC ${COMMON_SRC})
target_include_directories(nebula_core PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(nebula_core PUBLIC nebula_options nebula_sanitizers)

# Auto-discover multi-executable apps in apps/*/main.cpp
file(GLOB CHILDREN LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/apps/*")
foreach(child ${CHILDREN})
  if (IS_DIRECTORY "${child}" AND EXISTS "${child}/main.cpp")
    get_filename_component(app "${child}" NAME)
    file(GLOB_RECURSE APP_SRC CONFIGURE_DEPENDS "${child}/*.cpp")
    add_executable(${app} ${APP_SRC})
    target_link_libraries(${app} PRIVATE nebula_core nebula_options nebula_sanitizers)
    target_include_directories(${app} PRIVATE ${CMAKE_SOURCE_DIR}/include)
  endif()
endforeach()
