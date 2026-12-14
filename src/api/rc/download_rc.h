#ifndef __DOWNLOAD_RC_H__
#define __DOWNLOAD_RC_H__

#define VENDOR_ID 					0x1d87
#define DEVICE_ID 					0x356a
#define THREADS_MAX					4
#define PCIE_DEV_NOE_MAX 			5
#define TASK_USER_CMD_INIT_APP		1
#define TASK_USER_CMD_DEINIT_APP	2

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

struct task_context_t {
	RK_PCIE_HANDLES handles;
	struct pcie_task_attr_t task_attr;
	struct task_user_cmd_t user_cmd;
	pthread_t thr_recv_ep[THREADS_MAX];
	pthread_t thr_send_ep[THREADS_MAX];
	pthread_t thr_stream_speed;
	pthread_mutex_t mutex_stream_speed;
	unsigned int stream_speed_index;
	long buff_size;
	char pci_bus_address[PCI_BUS_MAX_NAME];
	char recv_ep_exit;
	char send_ep_exit;
	char stream_speed_exit;
};

struct pcie_dev_node_t {
	RK_PCIE_HANDLES rk_handle;
	struct pcie_dev_attr_t dev_attr;
	struct pcie_dev_mode devmode;
	struct task_context_t task_ctx;
};

struct rc_context_t {
	char file_path[PATH_MAX_NAME];
	int fd;
	long buff_size;
	struct pcie_dev_node_t dev_nodes[PCIE_DEV_NOE_MAX];
	struct pcie_dev_bus dev_bus;
};

#endif /** __DOWNLOAD_RC_H__ */