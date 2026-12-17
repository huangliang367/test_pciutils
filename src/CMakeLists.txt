cmake_minimum_required(VERSION 4.2.3)

add_library(cc_headers INTERFACE)
target_include_directories(cc_headers INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/framework/include
    ${CMAKE_CURRENT_SOURCE_DIR}/component
)

add_subdirectory(api)
add_subdirectory(component)
add_subdirectory(framework)
