OOT_INC ?= $(src)/../oot-inc
ccflags-y += -I$(OOT_INC)
ccflags-y += -I$(src) -I$(srctree)/drivers/devfreq
ccflags-y += -I$(src)/sunxi_device/hardware/
ccflags-y += -I$(src)/sunxi_device/hardware/lowlevel_lcd/
ccflags-y += -I$(src)/sunxi_device/hardware/lowlevel_tcon/
ccflags-y += -I$(src)/sunxi_device/hardware/lowlevel_hdmi20/
ccflags-y += -DCONFIG_ARCH_SUN60IW2=1
ccflags-y += -DCONFIG_AW_DRM_DE=1 -DCONFIG_AW_DRM_TCON=1 -DCONFIG_AW_DRM_TCON_TV=1 -DCONFIG_AW_DRM_TCON_TOP=1
ccflags-y += -DCONFIG_AW_DRM_HDMI_TX=1 -DCONFIG_AW_DRM_HDMI20=1 -DCONFIG_AW_DRM_BOOT_COLORBAR=0
ccflags-y += -Wno-missing-prototypes -Wno-missing-declarations -Wno-unused-function -Wno-unused-variable

sunxidrm-y := sunxi_drm_drv.o sunxi_fbdev_stub.o sunxi_drm_crtc.o sunxi_drm_intf.o sunxi_drm_notify.o \
	sunxi_drm_gem.o sunxi_drm_debug.o kernel_panic_printf.o \
	sunxi_drm_trace.o

# de
cur_dir := sunxi_device/hardware/lowlevel_de
ccflags-y += -I$(src)/$(cur_dir)/ -I$(src)/$(cur_dir)/csc/ -I$(src)/$(cur_dir)/cdc/ \
	-I$(src)/$(cur_dir)/snr/ -I$(src)/$(cur_dir)/sharp/ -I$(src)/$(cur_dir)/dci/ \
	-I$(src)/$(cur_dir)/dlc/ -I$(src)/$(cur_dir)/fcm/ -I$(src)/$(cur_dir)/bld/ \
	-I$(src)/$(cur_dir)/ovl/ -I$(src)/$(cur_dir)/scaler/ -I$(src)/$(cur_dir)/afbd/ \
	-I$(src)/$(cur_dir)/tfbd/ -I$(src)/$(cur_dir)/wb/ -I$(src)/$(cur_dir)/gamma/ \
	-I$(src)/$(cur_dir)/dither/ -I$(src)/$(cur_dir)/crc/ -I$(src)/$(cur_dir)/smbl/ \
	-I$(src)/$(cur_dir)/deband/ -I$(src)/$(cur_dir)/fmt/

sunxidrm-y += $(cur_dir)/de_backend.o $(cur_dir)/de_channel.o $(cur_dir)/sunxi_de.o \
	$(cur_dir)/de_top.o $(cur_dir)/de_frontend.o $(cur_dir)/wb/de_wb.o \
	$(cur_dir)/afbd/de_fbd_atw.o $(cur_dir)/tfbd/de_tfbd.o \
	$(cur_dir)/csc/de_csc.o $(cur_dir)/csc/de_csc_table.o $(cur_dir)/csc/de_csc_platform.o \
	$(cur_dir)/cdc/de_cdc.o $(cur_dir)/cdc/de_cdc_table.o $(cur_dir)/cdc/de_cdc_platform.o \
	$(cur_dir)/snr/de_snr.o $(cur_dir)/snr/de_snr_platform.o \
	$(cur_dir)/sharp/de_sharp.o $(cur_dir)/sharp/de_sharp_platform.o \
	$(cur_dir)/dci/de_dci.o $(cur_dir)/dci/de_dci_platform.o \
	$(cur_dir)/dlc/de_dlc.o $(cur_dir)/dlc/de_dlc_platform.o \
	$(cur_dir)/fcm/de_fcm.o $(cur_dir)/fcm/de_fcm_platform.o \
	$(cur_dir)/bld/de_bld.o $(cur_dir)/bld/de_bld_platform.o \
	$(cur_dir)/ovl/de_ovl.o $(cur_dir)/ovl/de_ovl_platform.o \
	$(cur_dir)/scaler/de_scaler.o $(cur_dir)/scaler/de_scaler_table.o $(cur_dir)/scaler/de_scaler_platform.o \
	$(cur_dir)/gamma/de_gamma.o $(cur_dir)/gamma/de_gamma_platform.o \
	$(cur_dir)/dither/de_dither.o $(cur_dir)/dither/de_dither_platform.o \
	$(cur_dir)/crc/de_crc.o $(cur_dir)/crc/de_crc_platform.o \
	$(cur_dir)/smbl/de_smbl.o $(cur_dir)/smbl/de_smbl_platform.o \
	$(cur_dir)/deband/de_deband.o $(cur_dir)/deband/de_deband_platform.o \
	$(cur_dir)/fmt/de_fmt.o $(cur_dir)/fmt/de_fmt_platform.o

# tcon + tcon_top
sunxidrm-y += sunxi_device/hardware/lowlevel_tcon/tcon_tv_reg.o \
	sunxi_device/hardware/lowlevel_tcon/tcon_top.o \
	sunxi_device/sunxi_tcon.o \
	sunxi_device/hardware/lowlevel_lcd/tcon_lcd.o \
	sunxi_device/sunxi_tcon_top.o

# hdmi
hdmidir := sunxi_device/hardware/lowlevel_hdmi20
sunxidrm-y += sunxi_drm_hdmi.o sunxi_device/sunxi_hdmi.o \
	$(hdmidir)/dw_dev.o $(hdmidir)/dw_avp.o $(hdmidir)/dw_edid.o $(hdmidir)/dw_fc.o \
	$(hdmidir)/dw_i2cm.o $(hdmidir)/dw_mc.o $(hdmidir)/dw_phy.o \
	$(hdmidir)/phy_top.o $(hdmidir)/phy_aw.o $(hdmidir)/phy_snps.o $(hdmidir)/phy_inno.o \
	$(hdmidir)/dw_cec.o $(hdmidir)/dw_hdcp.o $(hdmidir)/dw_hdcp22.o \
	$(hdmidir)/esm_lib/esm_host_lib_init.o $(hdmidir)/esm_lib/esm_host_lib_log.o \
	$(hdmidir)/esm_lib/esm_host_lib_auth.o $(hdmidir)/esm_lib/esm_host_lib_code.o \
	$(hdmidir)/esm_lib/esm_host_lib_exceptions.o $(hdmidir)/esm_lib/esm_host_lib_mailbox.o \
	$(hdmidir)/esm_lib/esm_host_lib_status.o

CFLAGS_sunxi_drm_trace.o := -I$(src)
obj-m += sunxidrm.o
