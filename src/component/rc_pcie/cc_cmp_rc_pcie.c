
#define LOG_TAG		"cmp_pcie_rc"
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "cc_pcie_type.h"
#include "cc_cmp_rc_pcie.h"
#include "cc_core_pcie_rc.h"
#include "cc_pci.h"

struct pcie_task_ctx_t {
	struct cc_cmp_pcie_task_attr_t task_attr;
	struct pcie_bus_t *pcie_bus;

	struct pcie_buff_t *recv_buff;
	struct pcie_buff_t *send_buff;
	
	struct pcie_task_msg_t *rc_msg;
	struct pcie_task_msg_t *ep_msg;

	void *mutex_send_buf;
	void *mutex_recv_buf;

	void *mutex_rc_msg;
	void *mutex_ep_msg;

	unsigned int recv_stream_index;
	unsigned int send_stream_index;

	int task_id;
	char pcie_task_init;
};

struct pcie_ep_control_t {
	struct pcie_ep_obj_info *ep_obj_info;
	struct pcie_task_ctx_t task_ctx[PCIE_DMA_TASK_MAX];

	struct cc_linked_list *msg_linked_list;
	void *mutex_msg_linked_list;
	void *mutex_msg_mem;
	void *thr_rc_msg;
	void *sem_rc_msg;
	unsigned char *rc_msg_mem;
	unsigned char rc_msg_exit;
	unsigned char *ep_status;
	unsigned char *user_cmd;
	unsigned char *bus_cmd; 
};

struct rk_pcie_ctx_t {
	struct pcie_ep_objs_t pcie_dev_objs;
	struct pcie_ep_control_t ep_ctl;
	int pcie_dev_init;
};

int cc_cmp_pcie_get_pci_bus_addresses(int vendor_id, int device_id, struct cc_cmp_pcie_dev_bus *dev_bus)
{
	struct pci_bus_t *bus;
	int i;

	if (!dev_bus) {
		fprintf(stderr, "pci bus is null");
		return -1;
	}

	memset(dev_bus, 0, sizeof(struct cc_cmp_pcie_dev_bus));
	bus = (struct pci_bus_t *)malloc(sizeof(struct pci_bus_t) * CC_PCI_DEV_MAX);
	if (!bus) {
		fprintf(stderr, "malloc pci bus fail.");
		return -2;
	}

	memset(bus, 0, sizeof(sizeof(struct pci_bus_t) * CC_PCI_DEV_MAX));
	dev_bus->dev_max_num = cc_core_pcie_get_bus_addresses_for_device(vendor_id, device_id, bus, CC_PCI_DEV_MAX);
	for (i = 0; i < dev_bus->dev_max_num; i++) {
		memcpy(dev_bus->pci_bus_address[i], bus[i].address, CC_PCI_BUS_MAX_NAME);
	}

	free(bus);
	return 0;
}

CC_HANDLES cc_cmp_pcie_device_init(struct cc_cmp_pcie_dev_attr_t *dev_attr)
{
	struct rk_pcie_ctx_t *rk_pcie_ctx;
	struct ep_dev_t *ep_dev = NULL;
	struct pcie_ep_control_t *ep_ctl = NULL;
	int ret, i;

	rk_pcie_ctx = (struct rk_pcie_ctx_t *)malloc(sizeof(struct rk_pcie_ctx_t));
	if (rk_pcie_ctx == NULL) {
		fprintf(stderr, "malloc pcie ctx fail\n");
		return NULL;
	}

	memset(rk_pcie_ctx, 0, sizeof(struct rk_pcie_ctx_t));
	rk_pcie_ctx->pcie_dev_objs.vendor_id = dev_attr->vendor_id;
	rk_pcie_ctx->pcie_dev_objs.device_id = dev_attr->device_id;
	memcpy(rk_pcie_ctx->pcie_dev_objs.ep_dev.pci_bus_address, dev_attr->pci_bus_address, CC_PCI_BUS_MAX_NAME);

	ep_dev = &rk_pcie_ctx->pcie_dev_objs.ep_dev;
	ep_ctl = &rk_pcie_ctx->ep_ctl;
	ep_dev->devExt = dev_attr->devExt;
	ret = cc_core_pcie_dev_init(&rk_pcie_ctx->pcie_dev_objs);
	if (ret != 0) {
		fprintf(stderr, "pcie dev init failed. ret = %d\n", ret);
		goto release;
	}

release:
	return rk_pcie_ctx;
}

int cc_cmp_pcie_device_open(CC_HANDLES handles, void **file)
{

}