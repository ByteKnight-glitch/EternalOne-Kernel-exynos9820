<h1 align="center">Eternal One Kernel — Linux 5.10.276 GKI 2.0 (<code>5.10-gki-research</code>)</h1>

<p align="center">
  <a href="https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/commits/5.10-gki-research"><img loading="lazy" src="https://img.shields.io/github/last-commit/ByteKnight-glitch/EternalOne-Kernel-exynos9820/5.10-gki-research?style=for-the-badge"/></a>
  <img loading="lazy" src="https://img.shields.io/badge/Linux-5.10.276%20GKI%202.0-2979FF?style=for-the-badge&logo=linux&logoColor=white"/>
  <img loading="lazy" src="https://img.shields.io/badge/Target-One%20UI%209.0%20%2F%20Android%2017-success?style=for-the-badge"/>
  <a href="https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/releases/tag/v5.10.276-d2s-r118"><img loading="lazy" src="https://img.shields.io/badge/Pre--release-r118-orange?style=for-the-badge&logo=github"/></a>
</p>

<p align="center">Live-booting <strong>Linux 5.10.276 (<code>android12-5.10-lts</code> GKI 2.0)</strong> forward-port for <strong>Samsung Exynos 9825 (Galaxy Note 10+ <code>d2s</code>)</strong>, running <strong>Eternal One 9.0 (One UI 9.0 / Android 17)</strong> on physical hardware.</p>

---

## Branches
| Branch | Target | Status | Description |
| :--- | :--- | :--- | :--- |
| [`oneui9`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui9) | One UI 9.0 (Android 17) | **Default** / Stable | Linux `4.14.356` production kernel — Android 17 BPF backports + `KernelSU-Next` + Note 10 CI |
| **`5.10-gki-research`** *(current)* | One UI 9.0 (Android 17) | **Active / Live Boot** | Linux `5.10.276` GKI 2.0 forward-port for Exynos 9825 (Galaxy Note 10+ `d2s`) |
| [`oneui9-susfs`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui9-susfs) | One UI 9.0 (Android 17) | WIP | SuSFS v2 kernel-side integration for Linux 4.14 |
| [`oneui8.5`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui8.5) | One UI 8.5 (Android 16) | Legacy / Stable | Previous `Eternal-One-v1` base kernel for Exynos 9825 (Galaxy Note 10) |

---

## Hardware Bring-Up Status (Physical `SM-N975F` / `d2s`)

| Subsystem | Driver / Stack | Status | Notes |
| :--- | :--- | :---: | :--- |
| **Boot / Android 17 / One UI 9.0** | `android12-5.10-lts` (`5.10.276`) | ✅ **Live** | Boots to unlocked One UI 9.0 Home Screen |
| **Storage & Security (FBE / Keymaster)** | UFS 3.0 + TEEGRIS 3.1 (`tzdev`) | ✅ **Live** | Keymaster 4.0 + FBE `/data` decrypt working |
| **Display (1440×3040 OLED)** | `dpu20` + `s6e3ha9` + `s2dos05` + `panel_bl` | ✅ **Live (`r109`)** | Full brightness scaling (`×100`), adaptive brightness, Gallery DPU20 `acq_fence` fix |
| **GPU & Graphics** | Mali-G76 (`bv_r38p1`) + ACPM DVFS | ✅ **Live** | `/dev/mali0` + live DVFS/ASV clock scaling |
| **Touchscreen & DT2W** | `sec_ts` (`y771_d`) + Sponge AOT | ✅ **Live** | Multi-touch + Double-Tap-to-Wake working |
| **S-Pen** | `wacom_w90xx` (`10-0056`) | ✅ **Live** | Hover & stylus input working |
| **Ultrasonic Fingerprint** | `QBT2000` (`drivers/fingerprint/`) + TEEGRIS | ✅ **Live** | Verified live unlock (`FW 2.0.2.1008`, `HAL deaths: 0`) |
| **USB 3.1 / ADB** | `dwc3-exynos` + `phy-exynos-usbdrd` + `max77705` | ✅ **Live** | Stable USB 3.1 ADB (`~90 MB/s`) with screen-off keep-alive |
| **Battery, Wired & Wireless Charging** | `max77705` + `exynos_adc` + `mfc_hal_charger` (`S2MIW04`/IDT) | ✅ **Live (`r113`)** | Live battery/temp, wired VBUS/BC1.2/CC charging (`r110`), wireless charging & Wireless PowerShare (`r113`) |
| **Bluetooth & BLE** | `bcm43xx` + `samsung_exynos` UART + `pcal6524` | ✅ **Live** | `State: ON`, `0 crashes`, BLE active (`/dev/ttySAC1`) |
| **Hardware Video Codec (MFC)** | `exynos/mfc` (`/dev/video6..11`) + `exynos-iovmm` | ✅ **Live (`r113`)** | 1080p/4K 30 FPS HW encoding (`ion_iovmm_map`, `r112`) & Gallery HW playback (`mfc_dec_g_crop`, `r113`) |
| **CPUFreq / Devfreq / Thermal** | `exynos-acme` + `acpm_dvfs` + `fvmap` + `exynos-tmu` | ✅ **Live** | 3 CPU clusters (`schedutil`), 10 devfreq buses, 7 TMU zones |
| **Real Exynos PM QoS** | `drivers/soc/samsung/exynos_pm_qos.c` | ✅ **Live** | Honors DPU `MIF`/`INT`/`DISP` floors (`1794`/`534`/`400 MHz`), fixes display stripes |
| **Exynos UFC (`sdhms`) & TZ-Safe SPI** | `exynos-ufc` + `spi-s3c64xx-exynos` | ✅ **Live** | `sdhms` `0 crashes`; TZ-protected SPI-1 (FP) & SPI-7 (eSE) skipped safely |
| **Cellular Modem (`S5000AP`)** | `mcu_ipc` + `shm_ipc` + `modem_v1` | ✅ **Live** | Baseband `N975FXXS9HWG9`, `cpboot-daemon`, `ril-daemon`, `cass` running |
| **Wi-Fi 6 (`BCM4375`)** | `bcmdhd_101_16` + `pcie-exynos-host-v0` + `dhd_custom_exynos` | ✅ **Live** | PCIe0 `0000:01:00.0`, `wlan0`/`swlan0`/`p2p0`, FW `18.41.117` via `ueventd` |
| **Reboot / Recovery / Power-Off** | `exynos9820-reboot.c` (PMU `INFORM2/3` + `SWRESET`/`PS_HOLD`) | ✅ **Live** | `adb reboot recovery`, normal reboot, and power-off working (`5.10.237-android12-9-31999025-abN975FXXU9HXJ1`) |
| **Full Audio (Speakers + Mic + VDMA)** | `abox` (`Calliope2`) + `abox_vdma` + `cs47l92` + dual `cs35l40` + `vts` + `d_madera` | ✅ **Live (`r118`)** | Dual speakers (`spk-prot.wmfw`), Calliope2 extra DSP FWs (`txse1/2/3`, `rxse`, DRAM `0x1E00000`), `madera-pinctrl` `active` (`AIF1/AIF3`), `CS47L92` rate controls + `1.8V`/`ext-cap` `MICBIAS1/2`, and 24-bit `UAIF0` `S24_LE` BCLK fix for clean mic capture |
| **Vibration / Haptics** | `cs40l2x` (`16-0040`) + `sec_vibrator` + `timed_output` | ✅ **Live (`r84`)** | `IVibrator/default` bound, linear haptic motor working |
| **Sensors (SensorHub SSP/BBD)** | `drivers/sensorhub/brcm/` (`BCM4775` SPI + `CONFIG_GPIO_SYSFS`) | ✅ **Live (`r86`)** | 33 h/w sensors (`LSM6DSO` accel/gyro, `AK09916C` mag, `LPS22H` baro, `TMD4907` light/prox), `RC:0 EC:0` |
| **Root (KernelSU-Next + ReZygisk)** | `KernelSU-Next` `dev` (`v3.4.2`, build `33809`) + ReZygisk | ✅ **Live (`r111`)** | Rebased onto `11c5ff88`, full root ADB & app management working |
| **2D Graphics (`Exynos G2D` + `Scaler`)** | `drivers/gpu/exynos/g2d/` (`/dev/g2d`) + `exynos/scaler` (`/dev/video50`, `/dev/m2m1shot_scaler0`) | ✅ **Live (`r100`)** | Real `iovmm_map`/`unmap` SysMMU support, V4L2 crop ioctls fixed for `libacryl`/`ExynosHWC` |
| **Camera (`fimc-is2` + SMFC + GDC + OIS)** | `fimc-is2` (DDK + RTA + OIS MCU) + `s2mpb02`/`03` + `smfc` (`/dev/video12`) + `camerapp-gdc` | ✅ **Live (`r104`)** | Live viewfinder (DPU20 DPP fix), rear lenses (`0.5x/1x/2x/4x`), and real photo capture working (`smfc` `is_multiplanar` + `vb2-dma-sg` IOVMM) |
| **SMB3 Server & Client (Storage Share)** | `fs/ksmbd/` (`CONFIG_SMB_SERVER=y`) + `fs/cifs/` (`CONFIG_CIFS=y`) | ✅ **Built (`r108`)** | Backported `namjaejeon/ksmbd` in-kernel SMB3 server + CIFS client for One UI Storage Share |
| **GKI LKM CFI Compatibility** | `kernel/module.c` (`__cfi_slowpath` stubs) | ✅ **Live (`r107`)** | Exports `__cfi_slowpath` / `__cfi_slowpath_diag` stubs when `!CONFIG_CFI_CLANG` for GKI LKM compatibility |
| **SuSFS v2.4.0 + AVC Spoofing + ThinLTO** | `susfs4ksu` `v2.4.0` + `CONFIG_LTO_CLANG_THIN=y` + release cmdline | ✅ **Live (`r111`)** | Full inline SuSFS v2.4.0 hooks + AVC Log Spoofing (`CMD_SUSFS_ENABLE_AVC_LOG_SPOOFING`), ThinLTO enabled |

---

## Known Issues
- **Face Recognition (userspace / TEEGRIS Blowfish TA):** Kernel TEEGRIS (`tzdev`), `SEC_FR` TA (`00000000-0000-0000-0000-5345435f4652`), front camera, and `face_cam_helper` are operational with zero SELinux denials, and `FaceBridge` (`libFaceService.so`) matches the stock N975F ABI, but the proprietary Blowfish TA currently exits early in `~1.5 ms` returning `ret=1, prog=0, state=0`. Ultrasonic Fingerprint (`QBT2000`) works normally.

## Building Locally
```bash
git clone -b 5.10-gki-research https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820.git
cd EternalOne-Kernel-exynos9820
make O=out ARCH=arm64 exynos9825_d2s_510_defconfig
make -j$(nproc) O=out ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- LLVM=1 LLVM_IAS=1 Image
```
See [`RESEARCH_ROADMAP.md`](RESEARCH_ROADMAP.md) for the complete bring-up history, architecture notes, and milestone log.

## Adding another Exynos 9820/9825 device

This tree is currently configured and validated for the Galaxy Note 10+ `d2s`; sharing an Exynos SoC does not make another phone plug-and-play. Treat each model and hardware revision as a separate board port, and use that device's stock DTB/DTBOs, vendor kernel sources, and firmware as references.

1. **Identify the exact target.** Record the model/codename, Exynos variant (9820 or 9825), board/hardware revisions, and the matching stock firmware. Do not assume that a 9820 device can use the 9825 board configuration, or vice versa.
2. **Port the device tree.** Reuse the SoC-level definitions under `arch/arm64/boot/dts/exynos/` (for example `exynos9820.dts` or `exynos9825.dts`) where applicable, then add the target's board-specific DT/DTBO data. Adapt panel, touch, regulators, GPIOs, sensors, cameras, memory reservations, and other peripherals from the target's own sources; do not copy `d2s` values blindly. Register new DTB/DTBO targets in the relevant Kbuild Makefiles and ensure the boot-image packaging step includes the right files.
3. **Create a separate kernel config.** Add a target-specific `arch/arm64/configs/exynos9820_<codename>_510_defconfig` or `exynos9825_<codename>_510_defconfig`, using `exynos9825_d2s_510_defconfig` only as a starting reference. Enable the drivers required by that board, update its local version, and remove or replace machine-specific settings such as the `d2s` initramfs path. Keep the existing `d2s` config unchanged.
4. **Build and validate incrementally.** Configure and build the new config, then build/package its DTB and overlays with the target's required toolchain and image format. Check the resulting config and DTB/DTBOs against the stock firmware before testing boot; bring up and verify critical hardware (storage, display, input, power, and radios) one subsystem at a time.

For example, after adding a config named for the target codename:

```bash
make O=out ARCH=arm64 exynos9825_<codename>_510_defconfig
make -j$(nproc) O=out ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- LLVM=1 LLVM_IAS=1 Image
```

Replace `exynos9825` with `exynos9820` when appropriate. These commands build the kernel image only; they do not automatically add or package a new device's DTB/DTBOs.

---

## Credits & Attribution
This kernel is derived from and gratefully credits:
- **Android Common Kernel (`android12-5.10-lts`)** & **Linux Kernel** contributors
- **[ExtremeROM / M62-backport](https://github.com/ExtremeXT/M62-backport)** by **@ExtremeXT** and ExtremeROM kernel contributors
- **[Eternal One](https://github.com/ByteKnight-glitch/EternalOne)** — companion One UI ROM project
- **EternityROM** — upstream project & contributors
- **Samsung Open Source** (Exynos 9825 driver reference)
- **[KernelSU-Next](https://github.com/KernelSU-Next/KernelSU-Next)** & **[simonpunk/susfs4ksu](https://gitlab.com/simonpunk/susfs4ksu)**

## License
Licensed under the **GNU General Public License v2.0 (GPLv2)** in accordance with the Linux kernel and upstream Samsung / ExtremeROM sources.
