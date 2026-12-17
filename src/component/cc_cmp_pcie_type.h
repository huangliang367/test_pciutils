#ifndef __CC_CMP_PCIE_TYPE_H__
#define __CC_CMP_PCIE_TYPE_H__

#include "cc_pcie_type.h"

enum E_BUF_STATE {
	E_BUF_IDLE = 0x0,
	E_BUF_USE = 0x1,
	E_BUF_LOCAL_LOCK = 0x2,
};

#pragma pack(push, 8)
struct pcie_buff_t {
	struct pcie_buff_node rc_node;
	struct pcie_buff_node ep_node;
	unsigned int index;
	unsigned char reserved[4];
	char lock;
};
#pragma pack(pop)

#pragma pack(push, 4)
struct pcie_bus_t {
	char rc_init;
	char ep_init;
	unsigned int magic_num;
#ifdef CONFIG_PCIE_RC
	unsigned int send_buff_num;
	unsigned int recv_buff_num;
	unsigned long long send_buff_size;
	unsigned long long recv_buff_szie;
#else
	unsigned int recv_buff_num;
	unsigned int send_buff_num;
	unsigned long long send_buff_size;
	unsigned long long recv_buff_szie;
#endif
};

#endif /** __CC_CMP_PCIE_TYPE_H__ */