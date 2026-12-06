cmake_minimum_required(VERSION 4.2.3)

set(SRC main.c)

add_executable(pciuitls-demo)

target_sources(pciuitls-demo PRIVATE ${SRC})
target_link_libraries(pciuitls-demo PRIVATE pci)
