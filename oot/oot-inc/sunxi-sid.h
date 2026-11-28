#ifndef _SHIM_SUNXI_SID_H_
#define _SHIM_SUNXI_SID_H_
#include <linux/types.h>
static inline int sunxi_get_soc_dvfs(u32 *dvfs) { if (dvfs) *dvfs = 0x496; return 0; }
static inline unsigned int sunxi_get_soc_markid(void) { return 0x5100; }
static inline unsigned int sunxi_get_soc_ver(void) { return 0x1; }
static inline int sunxi_get_soc_bin(void) { return 0; }
static inline int sunxi_get_module_param_from_sid(u32 *dst, u32 offset, u32 len) { return -ENODEV; }
#endif
