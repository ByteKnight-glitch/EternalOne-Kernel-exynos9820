<h1 align="center">Eternal One Kernel (Exynos 9820 / 9825)</h1>

<p align="center">
  <a href="https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/commits/oneui9"><img loading="lazy" src="https://img.shields.io/github/last-commit/ByteKnight-glitch/EternalOne-Kernel-exynos9820/oneui9?style=for-the-badge"/></a>
</p>

<p align="center">Linux <strong>4.14.356</strong> kernel for <strong>Samsung Exynos 9820 / 9825</strong> devices (Galaxy S10 / Note 10 series, target <code>d2s</code>), tailored for <strong>Eternal One 9.0 (One UI 9.0 / Android 17)</strong>.</p>

---

## Features (`oneui9` branch)
- **Base:** Linux `4.14.356` (OpenELA) for Exynos 9820 / 9825 (`d2s` / Galaxy Note 10+)
- **Android 16 / 17 BPF Backports:**
  - `BPF_MAP_TYPE_RINGBUF` (`mmap` & `poll` support for Android 17 Connectivity / Tethering)
  - `sk_lookup` and `bpf_get_netns_cookie` exposure
  - `bpf_sk_storage_get` / `bpf_sk_storage_delete` `sock_common` support
  - BPF uname compatibility for Android 17 `bpfloader`
- **Root (`KernelSU-Next`):**
  - Integrated **[sidex15/KernelSU-Next](https://github.com/sidex15/KernelSU-Next)** (`legacy-susfs-v2`) in manual hook mode (`CONFIG_KSU_MANUAL_HOOK=y`)
  - Complete non-GKI manual hooks for Android 14–17 (`execveat`, `vfs_read`, `newfstat_ret` for `init.rc` `ksud` injection, `faccessat`, `stat`, `devpts`, `sys_reboot`, `input_event`, SELinux LSM & seccomp hooks)

## Building
```bash
./build.sh -m d2s -k y
```
Output images (`boot.img`, `dtb.img`, `dtbo.img`) and flashable zip are generated under `build/out/d2s/`.

## Credits & Attribution
This kernel is derived from and gratefully credits:
- **[ExtremeROM / M62-backport](https://github.com/ExtremeXT/M62-backport)** by **@ExtremeXT** and ExtremeROM kernel contributors
- **[EternityROM / Eternal One](https://github.com/ByteKnight-glitch/EternalOne)** project
- **Samsung Open Source** & **OpenELA** (`4.14.356` LTS backports)
- **[sidex15/KernelSU-Next](https://github.com/sidex15/KernelSU-Next)** and **[KernelSU-Next](https://github.com/KernelSU-Next/KernelSU-Next)**

## License
Licensed under the **GNU General Public License v2.0 (GPLv2)** in accordance with the Linux kernel and upstream Samsung / ExtremeROM sources.
