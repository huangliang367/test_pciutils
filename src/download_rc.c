#include <stdio.h>
#include <stdlib.h>
#include <pci/pci.h>

int main(int argc, char *argv[])
{
	struct pci_access *pacc;
	struct pci_dev *dev;
	unsigned int domain, bus, device, function;

	if ((argc != 2) 
		|| (sscanf(argv[1], "%x:%x:%x.%x", &domain, &bus, &device, &function) != 4)) {
		fprintf(stderr, "Usage: %s DDDD:BB:DD.F\n", argv[0]);
		return EXIT_FAILURE;
	}

	if ((domain > 0xffff) || (bus > 0xff) || (device > 0x1f) || (function > 0x7)) 	{
		fprintf(stderr, "BDF out of range\n");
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

	pci_fill_info(dev, PCI_FILL_IDENT | PCI_FILL_CLASS | PCI_FILL_BASES | PCI_FILL_IRQ);
	printf("BDF %04x:%02x:%02x.%d\n", dev->domain, dev->bus, dev->dev, dev->func);
	printf("VID:DID %04x:%04x\n", dev->vendor_id, dev->device_id);
	printf("Class 0x%06x, IRQ %u\n", dev->device_class, dev->irq);
	
	pci_cleanup(pacc);
	return EXIT_SUCCESS;
}
