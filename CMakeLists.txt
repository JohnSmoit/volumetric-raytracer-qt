cmake_minimum_required(VERSION 3.27)

project(volumetric-raytracer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(LIBS_DIR lib)
set(DEPS_DIR deps)

find_package(Vulkan REQUIRED)

add_executable(volumetric-raytracer
    main.cpp
)

add_library(glfw STATIC IMPORTED)

set_target_properties(glfw PROPERTIES
    IMPORTED_LOCATION "${CMAKE_SOURCE_DIR}/${LIBS_DIR}/glfw/glfw3.lib"
)

target_include_directories(volumetric-raytracer PRIVATE
    "${CMAKE_SOURCE_DIR}/${DEPS_DIR}/glfw/include"
)

target_link_libraries(volumetric-raytracer PRIVATE Vulkan::Vulkan glfw)
