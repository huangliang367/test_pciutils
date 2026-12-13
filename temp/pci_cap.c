#include <stdio.h>
#include <stdlib.h>
#include <pci/pci.h>

static void print_names(struct pci_access *pacc, struct pci_dev *dev)
{
	char namebuf[256];

	printf("Vendor: %s\n", pci_lookup_name(pacc, namebuf, sizeof(namebuf), PCI_LOOKUP_VENDOR, dev->vendor_id));
	printf("Device: %s\n", pci_lookup_name(pacc, namebuf, sizeof(namebuf), PCI_LOOKUP_DEVICE, dev->device_id));
	printf("Class: %s\n", pci_lookup_name(pacc, namebuf, sizeof(namebuf), PCI_LOOKUP_CLASS, dev->device_class));
}

static void dump_capabilities(struct pci_dev *dev)
{
	u8 status = pci_read_byte(dev, 0x06);
	u8 header_type = pci_read_byte(dev, 0x0e);
	int ptr;
	int count = 0;

	if (!(status & 0x10)) {
		puts("No coventional capablities list");
		return;
	}

	ptr = pci_read_byte(dev, 0x34) & ~0x3;

	while ((ptr >= 0x40) && (ptr <= 0xfc) && (count++ < 48)) {
		u8 cap_id = pci_read_byte(dev, ptr);
		u8 next_ptr = pci_read_byte(dev, ptr + 1);

		printf("Capability: offset = 0x%02x, id = 0x%02x, next = 0x%02x\n", ptr, cap_id, next_ptr);

		if (cap_id == 0x10) {
			u16 pcie_cap = pci_read_word(dev, ptr + 2);
			u16 link_status = pci_read_word(dev, ptr + 0x12);
			printf("  [PCI Express] cap = 0x%04x, link_status = 0x%04x", pcie_cap, link_status);
		}

		putchar('\n');
		if (next_ptr == 0) {
			break;
		}
		ptr = next_ptr & ~0x3;
	}
	(void)header_type;
}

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

	print_names(pacc, dev);
	dump_capabilities(dev);

	pci_cleanup(pacc);
	return EXIT_SUCCESS;
}