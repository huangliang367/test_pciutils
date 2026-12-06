#!/bin/bash
# RK3588 (aarch64) 交叉编译脚本
# 用法:
#   ./build.sh          配置并编译
#   ./build.sh clean    删除构建目录后重新编译
set -e
cd "$(dirname "$0")"

PRESET=aarch64-linux

if [ "$1" = "clean" ]; then
  rm -rf build
fi

cmake --preset "$PRESET"
cmake --build --preset "$PRESET" -j"$(nproc)"

echo
echo "输出文件:"
file build/src/pciutils-demo
file build/src/get_device
file build/src/pci_config_read
