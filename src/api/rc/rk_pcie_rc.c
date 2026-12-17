#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rk_pcie_rc.h"
#include "cc_cmp_rc_pcie.h"

int rk_pcie_get_pci_bus_address(int vendor_id, int device_id, struct pcie_dev_bus *dev_bus)
{
	int ret, i;
	struct cc_cmp_pcie_dev_bus bus;

	ret = cc_cmp_pcie_get_pci_bus_addresses(vendor_id, device_id, &bus);
	if (ret == 0) {
		dev_bus->dev_max_num = bus.dev_max_num;
		for (i = 0; i < dev_bus->dev_max_num; i++) {
			memcpy(dev_bus->pci_bus_address[i], bus.pci_bus_address[i], PCI_BUS_MAX_NAME);
		}
	}

	return ret;
}

RK_PCIE_HANDLES rk_pcie_device_init(struct pcie_dev_attr_t *dev_attr)
{
	struct cc_cmp_pcie_dev_attr_t attr = {0};
	CC_HANDLES handles;

	attr.vendor_id = dev_attr->vendor_id;
	attr.device_id = dev_attr->device_id;
	memcpy(attr.pci_bus_address, dev_attr->pci_bus_address, CC_PCI_BUS_MAX_NAME);

	handles = cc_cmp_pcie_device_init(&attr);
	if (handles != NULL) {
		cc_cmp_pcie_device_open(handles, NULL);
	}

	return handles;
}