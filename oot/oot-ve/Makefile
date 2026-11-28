OOT_INC ?= $(src)/../oot-inc
ccflags-y += -I$(src) -I$(OOT_INC)
ccflags-y += -DCONFIG_ARCH_SUN60IW2=1 -Wno-missing-prototypes -Wno-missing-declarations -Wno-unused-function
obj-m += sunxi-ve.o
sunxi-ve-objs := cedar_ve.o flush_cache.o platforms/ve_plat_sun60iw2.o
