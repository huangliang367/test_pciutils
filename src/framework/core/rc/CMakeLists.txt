cmake_minimum_required(VERSION 4.2.3)

set(FWK_SOURCE "cc_core_pcie_rc.c")
add_library(fwk_rc)
target_sources(fwk_rc PRIVATE ${FWK_SOURCE})
target_include_directories(fwk_rc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(fwk_rc PRIVATE cc_headers pci)
