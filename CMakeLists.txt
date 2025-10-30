cmake_minimum_required(VERSION 3.16)

project(volumetric-raytracer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(volumetric-raytracer
    main.cpp
)


 target_compile_options(volumetric-raytracer PRIVATE
     "-fsanitize=address"
 )
 target_link_options(volumetric-raytracer PRIVATE
     "-fsanitize=address"
 )

target_link_libraries(volumetric-raytracer PRIVATE Qt6::Widgets)

set_target_properties(volumetric-raytracer PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
