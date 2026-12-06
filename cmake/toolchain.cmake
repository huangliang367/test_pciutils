# 交叉编译工具链:RK3588 (aarch64)
# 工具链:gcc-arm-10.3-2021.07-x86_64-aarch64-none-linux-gnu
#
# 用法:
#   1. 命令行指定:cmake -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain.cmake ...
#   2. 或在顶层 CMakeLists.txt 中 project() 之前 include 本文件

cmake_minimum_required(VERSION 4.2.3)

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(TOOLCHAIN_ROOT
    /home/hl/code/rk3588/forlinx_2004_r5_rc/OK3588_Linux_fs/prebuilts/gcc/linux-x86/aarch64/gcc-arm-10.3-2021.07-x86_64-aarch64-none-linux-gnu)
set(TOOLCHAIN_PREFIX aarch64-none-linux-gnu-)
set(TOOLCHAIN_BINDIR ${TOOLCHAIN_ROOT}/bin)

set(CMAKE_C_COMPILER   ${TOOLCHAIN_BINDIR}/${TOOLCHAIN_PREFIX}gcc)
set(CMAKE_CXX_COMPILER ${TOOLCHAIN_BINDIR}/${TOOLCHAIN_PREFIX}g++)

set(CMAKE_AR      ${TOOLCHAIN_BINDIR}/${TOOLCHAIN_PREFIX}ar      CACHE FILEPATH "Archiver")
set(CMAKE_RANLIB  ${TOOLCHAIN_BINDIR}/${TOOLCHAIN_PREFIX}ranlib  CACHE FILEPATH "Ranlib")
set(CMAKE_STRIP   ${TOOLCHAIN_BINDIR}/${TOOLCHAIN_PREFIX}strip   CACHE FILEPATH "Strip")
set(CMAKE_OBJCOPY ${TOOLCHAIN_BINDIR}/${TOOLCHAIN_PREFIX}objcopy CACHE FILEPATH "Objcopy")
set(CMAKE_OBJDUMP ${TOOLCHAIN_BINDIR}/${TOOLCHAIN_PREFIX}objdump CACHE FILEPATH "Objdump")
set(CMAKE_NM      ${TOOLCHAIN_BINDIR}/${TOOLCHAIN_PREFIX}nm      CACHE FILEPATH "Nm")

# 工具链自带的 sysroot(包含目标系统的头文件和库)
set(CMAKE_SYSROOT ${TOOLCHAIN_ROOT}/aarch64-none-linux-gnu/libc)
set(CMAKE_FIND_ROOT_PATH ${CMAKE_SYSROOT})

# 查找规则:程序在宿主机查找,头文件/库/包只在 sysroot 中查找
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
