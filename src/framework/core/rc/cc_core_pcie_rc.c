#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <pci/pci.h>
#include "cc_pci.h"
#include "cc_core_pcie_rc.h"

#define RK_OBJNAMELEN           1024
#define DRV_NAME				"/dev/pcie-rkep"

static int rk_device_name(struct pci_dev *d, char *buf)
{
	int n = snprintf(buf, CC_BUS_DEVICE_LEN, "%04x:%02x:%02x.%d", d->domain, d->bus, d->dev, d->func);
	if ((n < 0) || (n >= RK_OBJNAMELEN)) {
		fprintf(stderr, "File name too long");
		return -1;
	}

	return 0;
}

int cc_pci_init(int vendor_id, int device_id, char *dev_bus_address, void **dev_handle)
{
	struct pci_dev *dev;
	struct pci_access *pacc;
	char enable = '1';
	char bus_address[CC_BUS_DEVICE_LEN] = {0};
	char enable_path[RK_OBJNAMELEN] = {0};
	int enable_fd = -1;
	int ret = 0;

	pacc = pci_alloc();
	pci_init(pacc);
	pci_scan_bus(pacc);
	
	for (dev = pacc->devices; dev; dev = dev->next) {
		pci_fill_info(dev, PCI_FILL_IDENT | PCI_FILL_BASES | PCI_FILL_CLASS);
		if (dev->device_id == device_id && dev->vendor_id == vendor_id) {
			ret = rk_device_name(dev, bus_address);
			if (ret != 0) {
				continue;
			}

			if (0 != strncmp((char *)dev_bus_address, bus_address, CC_BUS_DEVICE_LEN)) {
				continue;
			}

			snprintf(enable_path, sizeof(enable_path), "%s/devices/%s/enable",
				 PCI_PATH_SYS_BUS_PCI, bus_address);
			enable_fd = open(enable_path, O_WRONLY);
			if (enable_fd < 0) {
				fprintf(stderr, "open %s failed: %s\n", enable_path, strerror(errno));
				ret = -1;
				break;
			}

			if (enable_fd > 0) {
				write(enable_fd, &enable, sizeof(enable));
				close(enable_fd);
			}

			ret = 0;
			break;
		}
	}

	pci_cleanup(pacc);
	return ret;
}

void *cc_kernel_api_probe(void *devExt, char *dev_path)
{
	int *pcie_rkep = NULL;
	int fd;

	pcie_rkep = (int *)malloc(sizeof(int));
	if (!pcie_rkep) {
		return NULL;
	}

	memset(pcie_rkep, 0, sizeof(int));
	*pcie_rkep = -1;

	fd = open(dev_path, O_RDWR);
	if (fd < 0) {
		fprintf(stderr, "open rkep: %s failed\n", dev_path);
	} else {
		fprintf(stdout, "open rkep: %s success.", dev_path);
	}

	*pcie_rkep = fd;
	return pcie_rkep;

err_out:
	if (pcie_rkep)
		free(pcie_rkep);
	return NULL;
}

int cc_core_pcie_dev_init(struct pcie_ep_objs_t *pcie_dev_objs)
{
	int ret;
	int i = 0;
	struct ep_dev_t *ep_dev;
	char buff[128];
	char *dev_path = NULL;

	ep_dev = &pcie_dev_objs->ep_dev;
	if (strlen(ep_dev->pci_bus_address) != 0) {
		sprintf(buff, "%s-%s", DRV_NAME, ep_dev->pci_bus_address);
		dev_path = buff;
	} else {
		dev_path = NULL;
	}

	ep_dev->pcieRkep = cc_kernel_api_probe(ep_dev->devExt, dev_path);
	if (!ep_dev->pcieRkep && !ep_dev->devExt) {
		fprintf(stderr, "rkep probe fail");
		return -1;
	}

	ret = cc_pci_init(pcie_dev_objs->vendor_id, pcie_dev_objs->device_id, ep_dev->pci_bus_address, NULL);
	if (ret != 0) {
		fprintf(stderr, "pci init fail, ret = %d\n", ret);
		return ret;
	}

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