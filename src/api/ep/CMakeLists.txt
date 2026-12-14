cmake_minimum_required(VERSION 4.2.3)

set(DOWNLOAD_EP_SRC download_ep.c)
add_executable(download_ep)
target_sources(download_ep PRIVATE ${DOWNLOAD_EP_SRC})
target_link_libraries(download_ep PRIVATE pci)