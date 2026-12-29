# Roadmap & Adaptation Tracker — Orange Pi 4 Pro

Last updated: `2026-12-29`

---

## Current Verified Baseline

| Layer | Current Version / Tag | Status |
| :--- | :--- | :--- |
| **Linux Kernel** | `7.4.0-sun60i-net+` (`wzk4work/linux-allwinner-a733` branch `a733-7.4` @ `f929902e9e53`, Release `v7.4.0-r2`) | Unattended cold-boot verified, 0 warnings, mainline `pinctrl-sun60i-a733` + `sun6i-dma`, all SMHC controllers at `50 MHz` |
| **OOT Drivers** | `sunxidrm`, `vipcore`, `sunxi-ve`, 5× `snd_soc_*` (`oot-dma` retired on 7.4+) | Built with GCC 14.2.0 on Debian 13; dual-compatible with 7.3 & 7.4; HDMI audio early-boot NULL guard fixed (`9cec09e`) |
| **Debian OS** | `Debian 13.8 (Trixie)` + `XFCE 4.20` (Release `v7.4.0-debian13-r2`) | Verified on eMMC & 64 GB TF card (`1005 MiB` `.img.xz`) |
| **Mesa / GPU Stack** | `Mesa 26.1.6-1~bpo13+1` (`trixie-backports`) | Open-source PowerVR BXM-4-64 Vulkan 1.2 + Zink GL/GLES verified |

---

## Completed Milestones

### SMHC Clock Reparenting, Wi-Fi 50 MHz SDR25 & `v7.4.0-r2` / `v7.4.0-debian13-r2` Releases (2026-12-29)
- [x] Merged & cherry-picked [linux-allwinner-a733#1](https://github.com/wzk4work/linux-allwinner-a733/pull/1) (`69518abb0c7e`, credit `@heiyt`) and extended `CLK_SET_RATE_NO_REPARENT` removal to `smhc0`/`smhc1`/`smhc3` (`5009b6d5eb93`), lifting eMMC sequential direct read from `10.5 MB/s` (`12 MHz`) to `40.4 MB/s` (`50 MHz` DDR52).
- [x] Capped `&sdc1` (AIC8800D80 Wi-Fi/BT) to `50 MHz` SDR25 (`f929902e9e53`) since mainline `sunxi-mmc` lacks SDR50/SDR104 delay-chain tuning — doubling Wi-Fi SSH stream throughput (`4.54 → 9.06 MB/s`) with zero SDIO errors.
- [x] Fixed latent `oot-drm` HDMI audio NULL-pointer boot race (`9cec09e`) exposed by ~4× faster eMMC boot.
- [x] Published `v7.4.0-r2` side-by-side kernel tarball and TF-card cold-boot verified `v7.4.0-debian13-r2` community image (`1005 MiB`).

### Mainline Linux `7.4` Adaptation & Mainlining Debt Reduction (2026-12-22)
- [x] Parameterized `scripts/build-kernel.sh` and `scripts/install-safe.sh` to derive test artifact names dynamically from `KREL` / `TEST_TAG`, and auto-select mainline `sun6i-dma` on Linux `>= 7.4`.
- [x] Rebased `a733-7.4` cleanly onto upstream `v7.4` (upstream `7.4` natively absorbed `ccu_helper_wait_for_lock` atomic poll and `SUNXI_PINCTRL_NCAT3_REG_LAYOUT`).
- [x] Adapted in-tree `aic8800_fdrv` (`ndo_do_ioctl` removal + `cfg80211_ops.{add,get,del}_key` `enum nl80211_key_type`) and `oot-drm` (`atomic_create_state`, `<drm/drm_fb_helper.h>` & `drm_simple_encoder_init` removal) to Linux `7.4`.
- [x] **Migrated to mainline `pinctrl-sun60i-a733.c` + `pinctrl-sun55i-a523-r.c`**: annotated all 165 DTS pin groups with `allwinner,pinmux`, verified identical IRQ bank mapping (`PB..PK = 0..9`, `PL..PM = 0..1`), deleted 2,851 lines of custom `pinctrl-sun60iw2*.c` (**0 diff vs upstream in `drivers/pinctrl/`**).
- [x] **Migrated to mainline `sun6i-dma.ko`** (`allwinner,sun60i-a733-dma`): verified ES8389 + HDMI audio playback with zero CPU 0 lockups, retiring `oot-dma` on `7.4+` (**0 diff vs upstream in `drivers/dma/`**).
- [x] Promoted `7.4.0-sun60i-net+` as default boot kernel with `7.3.6-sun60i-net+` preserved as fallback; passed unattended cold-boot `scripts/verify-board.sh` with 0 warnings.

---

## Active & Upcoming Milestones

### 1. Kernel 7.4 Stable & Future 7.5 Mainline Maintenance
- [ ] Track `7.4.x` stable point releases (`git rebase` on `a733-7.4` with much smaller delta now that `pinctrl` and `dma` are 100% upstream).
- [ ] Monitor Linux `7.5` / `linux-next` for upstream A733 CCU (`sun60i-a733-ccu`), `sunxi-wdt` (`allwinner,sun60i-a733-wdt`), `i2c-mv64xxx`, and `sun4i-i2s` / `sun50i-h6-dmic` drivers.
- [x] Publish `v7.4.0` release tarball & refreshed community `.img.xz` (`v7.4.0-r1`/`r2` & `v7.4.0-debian13-r1`/`r2`).

### 2. Graphics, NPU & Upstream Reduction
- [ ] **PowerVR Window Presentation**: Evaluate Wayland compositors (`labwc` / `weston` / `sway`) or Xorg DRI3/PRIME render offload so windowed Vulkan/Zink apps present via `sunxi-drm` without falling back to `llvmpipe`.
- [ ] **Mainline `etnaviv` VIP9000 Tracking**: Monitor upstream `etnaviv_hwdb.c` and Mesa Teflon for VIP9000 (`model=0x9000`, `productID=0x1000003b`) support.
- [ ] **Upstream PowerVR BVNC**: Track upstreaming `PVR_PACKED_BVNC(36, 56, 104, 183)` in `drivers/gpu/drm/imagination/pvr_device.c` (still not in `v7.4`).

### 3. Debian Continuous Maintenance (`13.x` → `14 Forky`)
- [ ] Track Debian `13.x` point releases and newer `trixie-backports` Mesa builds (check whether `PVR_I_WANT_A_BROKEN_VULKAN_DRIVER=1` is eventually dropped for BXM-4-64).
- [ ] Prepare for future Debian `14 (Forky)` upgrade once stable, reusing `.agents/skills/debian-upgrade/SKILL.md`.
