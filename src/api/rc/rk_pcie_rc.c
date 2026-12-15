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
