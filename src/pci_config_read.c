#include <stdio.h>
#include <stdlib.h>
#include <pci/pci.h>

int main(int argc, char *argv[])
{
	struct pci_access *pacc;
	struct pci_dev *dev;
	unsigned int domain, bus, device, function;
    unsigned int off;
	
	if ((argc != 3) || (sscanf(argv[1], "%x:%x:%x.%x", &domain, &bus, &device, &function) !=4) 
		|| (sscanf(argv[2], "%x", &off) != 1) || (off > 0xffc) || (off & 0x3)) {
		fprintf(stderr, "Usagen: %s DDDD:BB:DD.F offset\n", argv[0]);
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

	{
		u32 value = pci_read_long(dev, (int)off);
		printf("%04x:%02x:%02x.%d config[0x%03x] = 0x%08x\n", domain, bus, device, function, off, value);
	}

	pci_cleanup(pacc);
	return EXIT_SUCCESS;
}