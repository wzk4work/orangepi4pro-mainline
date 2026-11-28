#ifndef _SHIM_SUNXI_LOG_H_
#define _SHIM_SUNXI_LOG_H_
#include <linux/printk.h>
#include <linux/device.h>
#include <errcode/sunxi-err.h>
#include <errcode/sunxi-err-audio.h>
#define sunxi_err(dev, fmt, ...)   do { if (dev) dev_err(dev, fmt, ##__VA_ARGS__); else pr_err(fmt, ##__VA_ARGS__); } while (0)
#define sunxi_err_std(dev, err, fmt, ...) do { if (dev) dev_err(dev, fmt, ##__VA_ARGS__); else pr_err(fmt, ##__VA_ARGS__); } while (0)
#define sunxi_warn(dev, fmt, ...)  do { if (dev) dev_warn(dev, fmt, ##__VA_ARGS__); else pr_warn(fmt, ##__VA_ARGS__); } while (0)
#define sunxi_info(dev, fmt, ...)  do { if (dev) dev_info(dev, fmt, ##__VA_ARGS__); else pr_info(fmt, ##__VA_ARGS__); } while (0)
#define sunxi_debug(dev, fmt, ...) do { if (dev) dev_dbg(dev, fmt, ##__VA_ARGS__); else pr_debug(fmt, ##__VA_ARGS__); } while (0)
#endif
