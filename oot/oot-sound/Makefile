OOT_INC ?= $(src)/../oot-inc
ccflags-y += -DCONFIG_AW_DRM_HDMI20=1
ccflags-y += -I$(src)/pa -I$(src)/adapter -I$(src)/common -I$(src)/platform -I$(OOT_INC)
ccflags-y += -DCONFIG_ARCH_SUN60IW2=1 -DCONFIG_SND_SOC_SUNXI_PULSEAUDIO=1 -Wno-missing-prototypes -Wno-missing-declarations -Wno-unused-function

obj-m += snd_soc_sunxi_common.o
snd_soc_sunxi_common-y := adapter/snd_sunxi_adapter.o adapter/snd_sunxi_pcm_adapter.o \
	common/pcm_dmaengine.o common/snd_sunxi_pcm.o common/snd_sunxi_rxsync.o \
	common/snd_sunxi_jack_codec.o common/snd_sunxi_jack_extcon.o \
	common/snd_sunxi_jack_gpio.o common/snd_sunxi_jack_advance.o \
	common/snd_sunxi_jack.o common/snd_sunxi_common_utils.o common/snd_sunxi_common.o

obj-m += snd_soc_sunxi_i2s.o
snd_soc_sunxi_i2s-y := platform/snd_sunxi_i2s.o platform/platforms/snd_sun60iw2_i2s.o

obj-m += snd_soc_sunxi_mach.o
snd_soc_sunxi_mach-y := platform/snd_sunxi_mach.o platform/snd_sunxi_mach_utils.o

obj-m += snd_soc_es8323.o
snd_soc_es8323-y := codecs/es8323.o

obj-m += snd_soc_sunxi_codec_hdmi.o
snd_soc_sunxi_codec_hdmi-y := codecs/snd_sunxi_codec_hdmi.o
