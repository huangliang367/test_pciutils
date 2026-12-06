#include <stdio.h>
#include <pci/pci.h>

int main(void)
{
  struct pci_access *acc = pci_alloc();
  if (!acc) {
    fprintf(stderr, "pci_alloc failed\n");
    return 1;
  }

  pci_init(acc);
  pci_scan_bus(acc);

  int count = 0;
  for (struct pci_dev *dev = acc->devices; dev; dev = dev->next) {
    pci_fill_info(dev, PCI_FILL_IDENT | PCI_FILL_CLASS | PCI_FILL_IRQ);
    printf("%04x:%02x:%02x.%d  class %04x  vendor %04x device %04x  irq %d\n",
           dev->domain, dev->bus, dev->dev, dev->func,
           dev->device_class, dev->vendor_id, dev->device_id, dev->irq);
    count++;
  }
  printf("total: %d device(s), libpci %s\n", count, PCILIB_VERSION);

  pci_cleanup(acc);
  return 0;
}
