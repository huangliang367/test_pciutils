#ifndef __CC_PCIE_TYPE_H__
#define __CC_PCIE_TYPE_H__

#define PCIE_DMA_TASK_MAX		(255)
#define TASK_MSG_DATA_SIZE		(1504)

enum EBuff_Type {
	E_SEND = 0,
	E_RECV,
};

enum ETask_Msg_Type {
	E_TASK_MSG_NONE = 0,
	E_TASK_MSG_CREATE,
	E_TASK_MSG_DESTORY,
	E_TASK_MSG_USER,
	E_TASK_MSG_MAX,
};

struct pcie_buff_node {
	unsigned char *vir_addr;
	unsigned long long phy_addr;
	unsigned int size;
};

struct pcie_task_msg_t {
	enum ETask_Msg_Type type;
	int task_id;
	unsigned int size;
	char lock;
	unsigned char data[TASK_MSG_DATA_SIZE];
};


struct cc_linked_entry {
	void *data;
	struct cc_linked_entry *next;
	struct cc_linked_entry *prev;
	unsigned short heat;
};

struct cc_linked_list {
	unsigned int size;
	struct cc_linked_entry *head;
	struct cc_linked_entry *tail;
};

#endif /* __CC_PCIE_TYPE_H__ */