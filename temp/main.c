#include <stdio.h>
#include <stdlib.h>
#include <pci/pci.h>

int main(void)
{
	struct pci_access *pacc;
	struct pci_dev *dev;

	pacc = pci_alloc();
	if (pacc == NULL) {
		fprintf(stderr, "pci_alloc failed\n");
		return EXIT_FAILURE;
	}

	pci_init(pacc);
	pci_scan_bus(pacc);

	for (dev = pacc->devices; dev != NULL; dev = dev->next) {
		pci_fill_info(dev, PCI_FILL_IDENT | PCI_FILL_CLASS | PCI_FILL_BASES | PCI_FILL_IRQ);
		printf("%04x:%02x:%02x.%d "
			"vendor=%04x device=%04x class=%04x irq=%u\n",
		dev->domain, dev->bus, dev->dev, dev->func,
		dev->vendor_id, dev->device_id, dev->device_class, dev->irq);
	}

	pci_cleanup(pacc);
	return EXIT_SUCCESS;
}
