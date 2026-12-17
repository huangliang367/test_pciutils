
#ifndef __COMPONENT_INCLUDE_CC_RC_PCIE_H__
#define __COMPONENT_INCLUDE_CC_RC_PCIE_H__

#define CC_PCI_DEV_MAX			32
#define CC_PCI_BUS_MAX_NAME	16

typedef void* CC_HANDLES;

struct cc_cmp_pcie_dev_bus {
	int dev_max_num;
	char pci_bus_address[CC_PCI_DEV_MAX][CC_PCI_BUS_MAX_NAME];
};

struct cc_cmp_pcie_dev_attr_t {
	int vendor_id;
	int device_id;
	char pci_bus_address[CC_PCI_BUS_MAX_NAME];
	void *devExt;
};

struct cc_cmp_pcie_task_attr_t {
	unsigned int send_buff_num;
	unsigned int send_buff_size;
	unsigned int recv_buff_num;
	unsigned int recv_buff_size;
	void *pcie_file;
};

struct cc_cmp_pcie_dev_mode {
	unsigned short mode;
	unsigned short submode;
};

int cc_cmp_pcie_get_pci_bus_addresses(int vendor_id, int devcie_id, struct cc_cmp_pcie_dev_bus *pci_bus);
CC_HANDLES cc_cmp_pcie_device_init(struct cc_cmp_pcie_dev_attr_t *dev);
int cc_cmp_pcie_device_open(CC_HANDLES handles, void **file);

#endif /** __COMPONENT_INCLUDE_CC_RC_PCIE_H__ */