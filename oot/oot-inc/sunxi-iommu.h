#ifndef _SHIM_SUNXI_IOMMU_H_
#define _SHIM_SUNXI_IOMMU_H_
#include <linux/types.h>
typedef void (*sunxi_iommu_fault_cb)(void);
static inline void sunxi_iommu_register_fault_cb(sunxi_iommu_fault_cb cb, unsigned int master_id) {}
static inline int sunxi_enable_device_iommu(unsigned int master_id, bool flag) { return 0; }
#endif
