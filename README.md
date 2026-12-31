<h1 align="center">Eternal One Kernel (Exynos 9825 (Galaxy Note 10))</h1>

<p align="center">
  <a href="https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/commits/oneui9"><img loading="lazy" src="https://img.shields.io/github/last-commit/ByteKnight-glitch/EternalOne-Kernel-exynos9820/oneui9?style=for-the-badge"/></a>
  <a href="https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/releases/latest"><img loading="lazy" src="https://img.shields.io/github/v/release/ByteKnight-glitch/EternalOne-Kernel-exynos9820?style=for-the-badge&label=Note%2010%20CI%20Latest&color=2979FF"/></a>
  <a href="https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/actions/workflows/build-note10-oneui9.yml"><img loading="lazy" src="https://img.shields.io/github/actions/workflow/status/ByteKnight-glitch/EternalOne-Kernel-exynos9820/build-note10-oneui9.yml?branch=oneui9&style=for-the-badge&label=Build%20Status"/></a>
</p>

<p align="center">Linux <strong>4.14.356</strong> kernel for <strong>Samsung Exynos 9825 (Galaxy Note 10)</strong> devices, tailored for <strong>Eternal One 9.0 (One UI 9.0 / Android 17)</strong>.</p>

---

## Branches
| Branch | Target | Status | Description |
| :--- | :--- | :--- | :--- |
| **`oneui9`** *(current)* | One UI 9.0 (Android 17) | **Default** / Stable | Main branch — Android 17 BPF backports + `sidex15/KernelSU-Next` (`legacy-susfs-v2`) + Note 10 CI |
| [`oneui9-susfs`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui9-susfs) | One UI 9.0 (Android 17) | WIP | SuSFS v2 kernel-side integration for Linux 4.14 |
| [`5.10-gki-research`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/5.10-gki-research) | One UI 9.0 (Android 17) | **Active / Live (`r108`)** | Full Linux `5.10.276` GKI 2.0 forward-port for Exynos 9825 (`d2s`) — Display, GPU, Touch/DT2W, S-Pen, QBT2000 FP, USB ADB, BT/BLE, Wi-Fi 6, Modem, Audio + VDMA, Camera (`fimc-is2`/SMFC/GDC/OIS), Vibration (`CS40L2X`), 33 Sensors (`SSP/BBD`), G2D/Scaler, `ksmbd` Storage Share, `KernelSU-Next` + `SuSFS v2.4.0` + ThinLTO |
| [`oneui8.5`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui8.5) | One UI 8.5 (Android 16) | Legacy / Stable | Previous `Eternal-One-v1` base kernel for Exynos 9825 (Galaxy Note 10) |

## Supported Note 10 (Exynos 9825) Models in CI
| Codename | Device | Model |
| :--- | :--- | :--- |
| `d1` | Galaxy Note 10 | `SM-N970F` |
| `d1xks` | Galaxy Note 10 5G (Korea) | `SM-N971N` |
| `d2s` | Galaxy Note 10+ | `SM-N975F` |
| `d2x` | Galaxy Note 10+ 5G (Global) | `SM-N976B` |
| `d2xks` | Galaxy Note 10+ 5G (Korea) | `SM-N976N` |

## Features (`oneui9` branch)
- **Base:** Linux `4.14.356` (OpenELA) for Exynos 9825 (Galaxy Note 10)
- **Android 16 / 17 BPF Backports:**
  - `BPF_MAP_TYPE_RINGBUF` (`mmap` & `poll` support for Android 17 Connectivity / Tethering)
  - `sk_lookup` and `bpf_get_netns_cookie` exposure
  - `bpf_sk_storage_get` / `bpf_sk_storage_delete` `sock_common` support
  - BPF uname compatibility for Android 17 `bpfloader`
- **Root (`KernelSU-Next`):**
  - Integrated **[sidex15/KernelSU-Next](https://github.com/sidex15/KernelSU-Next)** (`legacy-susfs-v2`) in manual hook mode (`CONFIG_KSU_MANUAL_HOOK=y`)
  - Complete non-GKI manual hooks for Android 14–17 (`execveat`, `vfs_read`, `newfstat_ret` for `init.rc` `ksud` injection, `faccessat`, `stat`, `devpts`, `sys_reboot`, `input_event`, SELinux LSM & seccomp hooks)
- **Automated Builds:** GitHub Actions workflow builds flashable zips + `boot.img`, `dtb.img`, `dtbo.img` for all 5 Exynos 9825 Note 10 variants.

## Building Locally
```bash
git clone --recursive -b oneui9 https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820.git
cd EternalOne-Kernel-exynos9820
./build.sh -m d2s -k y
```
Replace `d2s` with `d1`, `d1xks`, `d2x`, or `d2xks`. Output images and flashable zip are generated under `build/out/<model>/`.

## Credits & Attribution
This kernel is derived from and gratefully credits:
- **[ExtremeROM / M62-backport](https://github.com/ExtremeXT/M62-backport)** by **@ExtremeXT** and ExtremeROM kernel contributors
- **[Eternal One](https://github.com/ByteKnight-glitch/EternalOne)** — companion One UI ROM project
- **EternityROM** — upstream project & contributors
- **Samsung Open Source** & **OpenELA** (`4.14.356` LTS backports)
- **[sidex15/KernelSU-Next](https://github.com/sidex15/KernelSU-Next)** and **[KernelSU-Next](https://github.com/KernelSU-Next/KernelSU-Next)**

## License
Licensed under the **GNU General Public License v2.0 (GPLv2)** in accordance with the Linux kernel and upstream Samsung / ExtremeROM sources.
