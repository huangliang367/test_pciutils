#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pci/pci.h>
#include "cc_pci.h"

#define RK_OBJNAMELEN           1024

static int rk_device_name(struct pci_dev *d, char *buf)
{
	int n = snprintf(buf, CC_BUS_DEVICE_LEN, "%04x:%02x:%02x.%d", d->domain, d->bus, d->dev, d->func);
	if ((n < 0) || (n >= RK_OBJNAMELEN)) {
		fprintf(stderr, "File name too long");
		return -1;
	}

	return 0;
}

int cc_core_pcie_get_bus_addresses_for_device(int vendor_id, int device_id, struct pci_bus_t *pci_bus, int support_device_max_num)
{
	struct pci_access *pacc;
	struct pci_dev *dev;
	int dev_max_num = 0;
	int ret;

	pacc = pci_alloc();
	pci_init(pacc);
	pci_scan_bus(pacc);

	for (dev = pacc->devices; dev; dev = dev->next) {
		pci_fill_info(dev, PCI_FILL_IDENT | PCI_FILL_BASES | PCI_FILL_CLASS);
		if ((dev->device_id == device_id) && (dev->vendor_id == vendor_id)) {
			if (dev_max_num >= support_device_max_num) {
				fprintf(stderr, "Max number of supported devices is %d, Current number of devices: %d\n", support_device_max_num, dev_max_num);
				break;
			}

			ret = rk_device_name(dev, pci_bus[dev_max_num].address);
			if (ret != 0) {
				fprintf(stderr, "get bus address error, ret = %d, device number = %d\n", ret, dev_max_num);
				continue;
			}
			dev_max_num++;
		}
	}

	pci_cleanup(pacc);
	return dev_max_num;
}