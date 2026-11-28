#ifndef _SHIM_LINUX_OF_GPIO_H_
#define _SHIM_LINUX_OF_GPIO_H_
#include <linux/gpio.h>
#include <linux/of.h>
#include <linux/gpio/consumer.h>
enum of_gpio_flags {
	OF_GPIO_ACTIVE_LOW = 0x1,
	OF_GPIO_SINGLE_ENDED = 0x2,
	OF_GPIO_OPEN_DRAIN = 0x4,
	OF_GPIO_TRANSITORY = 0x8,
	OF_GPIO_PULL_UP = 0x10,
	OF_GPIO_PULL_DOWN = 0x20,
};
static inline int of_get_named_gpio(const struct device_node *np, const char *propname, int index)
{
	return -ENOENT;
}
static inline int of_get_named_gpio_flags(const struct device_node *np, const char *propname,
					  int index, enum of_gpio_flags *flags)
{
	if (flags) *flags = 0;
	return -ENOENT;
}
#endif
