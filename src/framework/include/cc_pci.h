#ifndef __CC_PCI_H__
#define __CC_PCI_H__

#define CC_BUS_DEVICE_LEN		16

struct pci_bus_t {
	char address[CC_BUS_DEVICE_LEN];
};

#endif /** __CC_PCI_H__ */