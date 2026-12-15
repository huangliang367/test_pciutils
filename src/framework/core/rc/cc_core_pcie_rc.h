#ifndef __CC_CORE_PCIE_RC_H__
#define __CC_CORE_PCIE_RC_H__
#include "cc_pci.h"

int cc_core_pcie_get_bus_addresses_for_device(int vendor_id, int device_id, struct pci_bus_t *pci_bus, int support_device_max_num);

#endif /** __CC_CORE_PCIE_RC_H__ */