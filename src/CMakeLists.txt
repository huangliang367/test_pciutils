cmake_minimum_required(VERSION 4.2.3)

set(SRC main.c)
add_executable(pciutils-demo)
target_sources(pciutils-demo PRIVATE ${SRC})
target_link_libraries(pciutils-demo PRIVATE pci)

set(GET_DEVICE_SRC get_device.c)
add_executable(get_device)
target_sources(get_device PRIVATE ${GET_DEVICE_SRC})
target_link_libraries(get_device PRIVATE pci)

set(PCI_CONFIG_READ_SRC pci_config_read.c)
add_executable(pci_config_read)
target_sources(pci_config_read PRIVATE ${PCI_CONFIG_READ_SRC})
target_link_libraries(pci_config_read PRIVATE pci)
