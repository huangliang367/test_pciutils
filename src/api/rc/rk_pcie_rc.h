#ifndef __RK_PCIE_RC_H__
#define __RK_PCIE_RC_H__

#define PCI_DEV_MAX					5
#define PCI_BUS_MAX_NAME			32
#define BUFF_SIZE					4096

#define PATH_MAX_NAME				256

typedef void* RK_PCIE_HANDLES;

struct task_user_cmd_t {
	unsigned int cmd;
};

struct pcie_dev_bus {
	int dev_max_num;
	char pci_bus_address[PCI_DEV_MAX][PCI_BUS_MAX_NAME];
};

struct pcie_dev_attr_t {
	int vendor_id;
	int device_id;
	char pci_bus_address[PCI_BUS_MAX_NAME];
};

struct pcie_task_attr_t {
	unsigned int send_buff_num;
	unsigned int send_buff_size;
	unsigned int recv_buff_num;
	unsigned int recv_buff_size;
};

struct pcie_dev_mode {
	unsigned short mode;
	unsigned short sub_mode;
};

int rk_pcie_get_pci_bus_address(int vendor_id, int device_id, struct pcie_dev_bus *pci_bus);
RK_PCIE_HANDLES rk_pcie_device_init(struct pcie_dev_attr_t *dev_attr);

#endif /** __RK_PCIE_RC_H__ */