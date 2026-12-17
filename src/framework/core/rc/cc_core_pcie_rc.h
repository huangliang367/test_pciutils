#ifndef __CC_CORE_PCIE_RC_H__
#define __CC_CORE_PCIE_RC_H__
#include "cc_pci.h"

struct ep_dev_t {
	struct pci_dev *dev;
	void *bar0_vir_addr;
	void *bar1_vir_addr;
	void *bar2_vir_addr;
	void *bar4_vir_addr;
	void *bar5_vir_addr;
	unsigned char pci_bus_address[CC_BUS_DEVICE_LEN];
	void *devExt;
	void *pcieRkep;
};

struct pcie_ep_objs_t {
	int vendor_id;
	int device_id;
	struct ep_dev_t ep_dev;
};

int cc_core_pcie_get_bus_addresses_for_device(int vendor_id, int device_id, struct pci_bus_t *pci_bus, int support_device_max_num);
int cc_core_pcie_dev_init(struct pcie_ep_objs_t *pcie_dev_objs);

#endif /** __CC_CORE_PCIE_RC_H__ */