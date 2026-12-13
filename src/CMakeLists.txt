cmake_minimum_required(VERSION 4.2.3)

set(DOWNLOAD_RC_SRC download_rc.c)
add_executable(download_rc)
target_sources(download_rc PRIVATE ${DOWNLOAD_RC_SRC})
target_link_libraries(download_rc PRIVATE pci)

set(DOWNLOAD_EP_SRC download_ep.c)
add_executable(download_ep)
target_sources(download_ep PRIVATE ${DOWNLOAD_EP_SRC})
target_link_libraries(download_ep PRIVATE pci)