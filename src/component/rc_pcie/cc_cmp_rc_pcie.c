
#define LOG_TAG		"cmp_pcie_rc"
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "cc_cmp_rc_pcie.h"
#include "cc_core_pcie_rc.h"
#include "cc_pci.h"


int cc_cmp_pcie_get_pci_bus_addresses(int vendor_id, int device_id, struct cc_cmp_pcie_dev_bus *dev_bus)
{
	struct pci_bus_t *bus;
	int i;

	if (!dev_bus) {
		fprintf(stderr, "pci bus is null");
		return -1;
	}

	memset(dev_bus, 0, sizeof(struct cc_cmp_pcie_dev_bus));
	bus = (struct pci_bus_t *)malloc(sizeof(struct pci_bus_t) * CC_PCI_DEV_MAX);
	if (!bus) {
		fprintf(stderr, "malloc pci bus fail.");
		return -2;
	}

	memset(bus, 0, sizeof(sizeof(struct pci_bus_t) * CC_PCI_DEV_MAX));
	dev_bus->dev_max_num = cc_core_pcie_get_bus_addresses_for_device(vendor_id, device_id, bus, CC_PCI_DEV_MAX);
	for (i = 0; i < dev_bus->dev_max_num; i++) {
		memcpy(dev_bus->pci_bus_address[i], bus[i].address, CC_PCI_BUS_MAX_NAME);
	}

	free(bus);
	return 0;
}