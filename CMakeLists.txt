cmake_minimum_required(VERSION 4.2.3)

# include(cmake/toolchain.cmake)

project(test_pciutils C)

add_subdirectory(extern_libs/pciutils-3.6.4)
add_subdirectory(src)