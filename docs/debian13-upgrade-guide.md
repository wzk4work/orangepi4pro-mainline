# Orange Pi 4 Pro (`Linux 7.3.6`) 升级 Debian 13 (Trixie) 与 Mesa 26.1.6 PowerVR Vulkan 指南

本文记录在已移植主线 **`Linux 7.3.6-sun60i+`** 内核的 Orange Pi 4 Pro (Allwinner A733) 上，将系统由 **Debian 12 (Bookworm)** 原地无损升级至 **Debian 13 (Trixie)**、通过 `trixie-backports` 安装 **Mesa `26.1.6`** 跑通 **100% 开源 PowerVR BXM-4-64 Vulkan 1.2 + Zink OpenGL/GLES**，以及打包与实机验证 TF 卡启动镜像的完整避坑经验。

---

## 一、升级前必查与准备工作

1. **检查 `/var/log`（`orangepi-ramlog` 50 MiB `zram1`）可用空间**
   - 跨大版本全量升级约写入 `15+ MiB` 的 `dpkg`/`apt` 日志。若 `/var/log/sysstat` 占用过高导致剩余空间不足，极易在升级中途写满 `/var/log` 引发 `dpkg` 中断。
   - 升级前务必释放空间：
     ```bash
     sudo rm -f /var/log/sysstat/sa[0-9]* /var/log/sysstat/sar[0-9]*
     sudo journalctl --vacuum-size=2M
     df -h /var/log
     ```
2. **备份关键文件并锁定板级原厂包**
   - 备份 `/boot`、`/etc/apt`、`/etc/X11/xorg.conf.d`、`/usr/lib/orangepi`、`/lib/firmware/powervr`、`/lib/firmware/aic8800d80` 与 NPU 运行时库（`/usr/lib/libNBGlinker.so`、`/usr/lib/libVIPhal.so`）。
   - 使用 `apt-mark hold` 锁定板级硬件/固件/U-Boot 包（避免升级覆盖手工修改的蓝牙脚本或移除 AIC8800 固件）：
     ```bash
     sudo apt-mark hold \
       orangepi-bsp-cli-orangepi4pro \
       orangepi-bsp-desktop-orangepi4pro \
       orangepi-firmware \
       orangepi-plymouth-theme \
       linux-u-boot-orangepi4pro-current \
       wiringpi
     ```
   - 如需保留原厂 `6.6.98` 回退内核，也一并 `hold` 对应的 `linux-image-*` / `linux-dtb-*` / `linux-headers-*`。
   - **注意**：不要 `hold` `orangepi-config`（其依赖的 `software-properties-common` 已从 Debian 13 移除）和 `orangepi-bookworm-desktop-xfce`。
3. **确认 merged-`/usr` 与 `tmux` 会话**
   - 确认 `/bin`、`/lib`、`/sbin` 均软链指向 `/usr/*`，并始终在 `tmux` 或串口下执行升级。

---

## 二、两阶段安全升级至 Debian 13 (Trixie)

```bash
# 1. 切换 APT 源至 trixie（将 /etc/apt/sources.list 与 debian-security.sources 中的 bookworm 改为 trixie）
sudo sed -i 's/bookworm/trixie/g' /etc/apt/sources.list /etc/apt/sources.list.d/debian-security.sources
sudo apt-get update

# 2. 先模拟演练确认无核心包被误删
apt-get full-upgrade -s

# 3. 预下载全部 .deb 后执行两阶段升级（默认保留本地修改过的配置）
export DEBIAN_FRONTEND=noninteractive
export APT_LISTCHANGES_FRONTEND=none
DPKG_OPTS="-o Dpkg::Options::=--force-confdef -o Dpkg::Options::=--force-confold"

sudo -E apt-get -y -d full-upgrade
sudo -E apt-get $DPKG_OPTS -y upgrade --without-new-pkgs
sudo -E apt-get $DPKG_OPTS -y full-upgrade
sudo dpkg --audit
```

**重启前必核验**：
- 确认 `/boot/orangepiEnv.txt`、`uImage-7.3.6-sun60i+`（`ARM`, `< 28 MiB`）、`uInitrd-7.3.6-sun60i+`（`ARM`）、`dtb-7.3.6-sun60i+` 完好；
- 确认 `/lib/firmware/powervr/rogue_36.56.104.183_v1.fw`、`/etc/X11/xorg.conf.d/10-sunxi-drm.conf`、`/usr/lib/orangepi/orangepi-hardware-optimization` 未被覆盖；
- 执行 `sudo sshd -t` 验证 OpenSSH 10.0 配置无语法错误后重启。

---

## 三、Debian 13 (`systemd 257`) 下蓝牙冷启修复

在 Debian 13 及无连网冷启场景下，`rfkill0`（蓝牙）默认软阻塞，且原脚本先写 `lpm=1` 再写 `btwrite=1` 不会在 `bt_wake` 引脚上产生唤醒上升沿，导致 `hciattach_opi` 发送 `HCI_Reset (03 0c 00)` 超时。

将 `/usr/lib/orangepi/orangepi-hardware-optimization` 中 `orangepi4pro` 分支的蓝牙附着段改为：

```bash
(while [[ ! -e /proc/bluetooth/sleep/btwrite || ! -d /sys/class/net/wlan0 ]]; do sleep 1; done; \
 sleep 1; \
 for _r in /sys/class/rfkill/rfkill*; do \
   [ "$(cat "$_r/type" 2>/dev/null)" = "bluetooth" ] && echo 1 > "$_r/state" 2>/dev/null || true; \
 done; \
 for _i in 1 2 3; do \
   echo 0 > /proc/bluetooth/sleep/lpm 2>/dev/null || true; \
   echo 0 > /proc/bluetooth/sleep/btwrite 2>/dev/null || true; \
   sleep 0.2; \
   echo 1 > /proc/bluetooth/sleep/btwrite; \
   /usr/bin/hciattach_opi -n -s 1500000 /dev/ttyS1 aic 1500000 flow && break; \
   sleep 2; \
 done) &
```

实测在无 Wi-Fi 连接的 TF 卡彻底冷启下，`hci0` 自动 `UP RUNNING`（HCI/LMP `5.4 (0xd)`，`errors: 0`），`bluetoothctl scan` 可立即发现周边 BLE 设备。

---

## 四、安装 `trixie-backports` Mesa 26.1.6 跑通 PowerVR Vulkan 1.2 + Zink

```bash
sudo apt-get install -t trixie-backports -y mesa-vulkan-drivers vulkan-tools
```

### 4.1 PowerVR Vulkan 1.2 识别实测

```bash
PVR_I_WANT_A_BROKEN_VULKAN_DRIVER=1 vulkaninfo --summary
```

实测直接识别 A733 真实硅片 BVNC `36.56.104.183`（`deviceID = 0x36104183`）：

```text
GPU0:
	apiVersion         = 1.2.354
	driverVersion      = 26.1.6
	vendorID           = 0x1010
	deviceID           = 0x36104183
	deviceType         = PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU
	deviceName         = PowerVR B-Series BXM-4-64 MC1
	driverID           = DRIVER_ID_IMAGINATION_OPEN_SOURCE_MESA
	driverName         = Imagination open-source Mesa driver
	driverInfo         = Mesa 26.1.6-1~bpo13+1
	conformanceVersion = 1.3.8.4
```

### 4.2 Zink OpenGL / OpenGL ES 硬件执行验证

```bash
MESA_LOADER_DRIVER_OVERRIDE=zink PVR_I_WANT_A_BROKEN_VULKAN_DRIVER=1 eglinfo -B
```

- `OpenGL compatibility profile renderer`: `zink Vulkan 1.2(PowerVR B-Series BXM-4-64 MC1 (IMAGINATION_OPEN_SOURCE_MESA))`（OpenGL `2.1 Mesa 26.1.6-1~bpo13+1`）
- `OpenGL ES profile renderer`: `zink Vulkan 1.2(PowerVR B-Series BXM-4-64 MC1 (IMAGINATION_OPEN_SOURCE_MESA))`（OpenGL ES `2.0 Mesa 26.1.6-1~bpo13+1`）
- `/proc/interrupts` 中 GPU IRQ 实测由 `58 → 298` 正常递增，全程零 `dmesg` 告警。
- **说明**：双 DRM 节点（`sunxi-drm` 纯显示 + `powervr` 纯渲染）下 Xorg 当前未启用 DRI3，X11 窗口呈现会退回 `llvmpipe`；离屏渲染、Vulkan Compute、EGL Surfaceless / Device 及 Wayland 合成器可直接经 `/dev/dri/renderD128` 跑在 PowerVR 硬件上。

---

## 五、TF 卡引导关键修复（`&sdc0`）

若制作并烧录 TF 卡启动镜像，务必使用包含 `linux-allwinner-a733` commit `0d8394ca0` 之后的 DTB（修复了 `&sdc0` 的 `PF6` 卡检测极性 `GPIO_ACTIVE_HIGH`、`cd-debounce-delay-ms = <200>` 及 3.3V `max-frequency = <50000000>`）。实测 64 GB SDXC TF 卡可自动完成首启扩容、Wi-Fi 6、蓝牙 5.4、XFCE 4.20 桌面、双声卡、PowerVR Vulkan/Zink 与 NPU `vpm_run`（`12.89 ms`）全部冷启验收。
