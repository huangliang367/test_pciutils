cmake_minimum_required(VERSION 4.2.3)

set(DOWNLOAD_RC_SRC "download_rc.c" "rk_pcie_rc.c")
add_executable(download_rc)
target_sources(download_rc PRIVATE ${DOWNLOAD_RC_SRC})
target_link_libraries(download_rc PRIVATE cmp_rc fwk_rc)