#include <stdio.h>
#include <stdlib.h>
#include <pci/pci.h>

int main(int argc, char *argv[])
{
	struct pci_access *pacc;
	struct pci_dev *dev;
	unsigned int domain, bus, device, function;
	int i;

	if ((argc != 2) || (sscanf(argv[1], "%x:%x:%x.%x", &domain, &bus, &device, &function) != 4)) {
		fprintf(stderr, "Usage: %s DDDD:BB:DD.F\n", argv[0]);
		return EXIT_FAILURE;
	}

	pacc = pci_alloc();
	if (pacc == NULL) {
		fprintf(stderr, "pci_alloc failed\n");
		return EXIT_FAILURE;
	}

	pci_init(pacc);
	dev = pci_get_dev(pacc, domain, bus, device, function);
	if (!dev) {
		fprintf(stderr, "pci_get_dev failed\n");
		pci_cleanup(pacc);
		return EXIT_FAILURE;
	}

	pci_fill_info(dev, PCI_FILL_IDENT | PCI_FILL_BASES);
	printf("Device %04x:%02x:%02x.%d\n", dev->domain, dev->bus, dev->dev, dev->func);

	for (i = 0; i < 6; i++) {
		if (dev->base_addr[i] == 0)
			continue;
		printf("BAR%d base/address = 0x%llx\n", i, (unsigned long long)dev->base_addr[i]);
	}

	pci_cleanup(pacc);
	return EXIT_SUCCESS;
}