# 由 pciutils-3.6.4 的 Makefile(顶层 + lib/Makefile + lib/configure)转换而来
# 只构建静态库 libpci.a,不构建 lspci / setpci / example

cmake_minimum_required(VERSION 4.2.3)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
  message(FATAL_ERROR "此 CMake 移植只支持 Linux(对应 configure 的 linux 分支)")
endif()

set(PCIUTILS_VERSION 3.6.4)

# 对应 Makefile 中的 ZLIB= / DNS= / HWDB=(交叉编译默认全关)
option(PCIUTILS_ZLIB "支持压缩的 pci.ids.gz(需要 zlib)" OFF)
option(PCIUTILS_DNS  "通过 DNS 解析设备 ID(需要 libresolv)" OFF)
option(PCIUTILS_HWDB "通过 udev hwdb 解析设备名(需要 libudev)" OFF)
set(PCIUTILS_IDS_DIR "/usr/local/share" CACHE PATH "pci.ids 数据库所在目录")

# ---- 生成 lib/config.h(替代 lib/configure 的检测逻辑) ----
string(TOUPPER "${CMAKE_SYSTEM_PROCESSOR}" PCI_ARCH_UPPER)

if(PCIUTILS_ZLIB)
  find_package(ZLIB REQUIRED)
  set(PCI_IDS_FILE "pci.ids.gz")
else()
  set(PCI_IDS_FILE "pci.ids")
endif()

if(PCIUTILS_DNS)
  set(PCI_ID_DOMAIN "pci.id.ucw.cz")
endif()

# 在构建目录生成安装风格的头文件布局 include/pci/(含 config.h),
# 使使用者可以用标准方式 #include <pci/pci.h>
set(PCI_INCLUDE_DIR ${CMAKE_CURRENT_BINARY_DIR}/include)
file(MAKE_DIRECTORY ${PCI_INCLUDE_DIR}/pci)
foreach(h pci.h header.h types.h)
  configure_file(lib/${h} ${PCI_INCLUDE_DIR}/pci/${h} COPYONLY)
endforeach()
configure_file(lib/config.h.in ${PCI_INCLUDE_DIR}/pci/config.h)

# ---- libpci.a ----
# 对应 lib/Makefile 的 OBJS:基础源文件 + Linux 的 sysfs/proc
# (aarch64 不编译 i386-ports.c;PCI_HAVE_PM_DUMP 已含在基础列表中)
add_library(pci STATIC
  lib/init.c
  lib/access.c
  lib/generic.c
  lib/dump.c
  lib/names.c
  lib/filter.c
  lib/names-hash.c
  lib/names-parse.c
  lib/names-net.c
  lib/names-cache.c
  lib/names-hwdb.c
  lib/params.c
  lib/caps.c
  lib/sysfs.c
  lib/proc.c
)

# 头文件搜索路径:
#  PUBLIC  include/ 与 include/pci/ —— 使用者可 #include <pci/pci.h> 或 <pci.h>
#  库自身源文件里的 #include "config.h" 经 include/pci/ 解析
target_include_directories(pci PUBLIC
  ${PCI_INCLUDE_DIR}
  ${PCI_INCLUDE_DIR}/pci
)

# 对应顶层 Makefile 的 CFLAGS 警告选项
target_compile_options(pci PRIVATE
  -Wall -W -Wno-parentheses -Wstrict-prototypes -Wmissing-prototypes
)

# 静态库的依赖记录下来,链接进最终可执行文件时自动带上
if(PCIUTILS_ZLIB)
  target_link_libraries(pci PUBLIC ZLIB::ZLIB)
endif()
if(PCIUTILS_DNS)
  target_link_libraries(pci PUBLIC resolv)
endif()
if(PCIUTILS_HWDB)
  find_library(UDEV_LIBRARY udev REQUIRED)
  target_link_libraries(pci PUBLIC ${UDEV_LIBRARY})
endif()
