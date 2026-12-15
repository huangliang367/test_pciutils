cmake_minimum_required(VERSION 4.2.3)
cmake_minimum_required(VERSION 4.2.3)

set(CMP_SOURCE "cc_cmp_rc_pcie.c")
add_library(cmp_rc)
target_sources(cmp_rc PRIVATE ${CMP_SOURCE})
target_include_directories(cmp_rc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(cmp_rc PRIVATE fwk_rc cc_headers)