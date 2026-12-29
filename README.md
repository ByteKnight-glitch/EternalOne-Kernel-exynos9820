<h1 align="center">Eternal One Kernel — SuSFS v2 (`oneui9-susfs`)</h1>

<p align="center">
  <a href="https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/commits/oneui9-susfs"><img loading="lazy" src="https://img.shields.io/github/last-commit/ByteKnight-glitch/EternalOne-Kernel-exynos9820/oneui9-susfs?style=for-the-badge"/></a>
</p>

<p align="center">Development branch integrating <strong>SuSFS v2 for Linux 4.14.356</strong> with <strong>sidex15/KernelSU-Next (<code>legacy-susfs-v2</code>)</strong> on <strong>Samsung Exynos 9825 (Galaxy Note 10)</strong> for <strong>Eternal One 9.0 (One UI 9.0 / Android 17)</strong>.</p>

---

## Branches
| Branch | Target | Status | Description |
| :--- | :--- | :--- | :--- |
| [`oneui9`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui9) | One UI 9.0 (Android 17) | **Default** / Stable | Main branch — Android 17 BPF backports + `sidex15/KernelSU-Next` (`legacy-susfs-v2`) + Note 10 CI |
| **`oneui9-susfs`** *(current)* | One UI 9.0 (Android 17) | WIP | SuSFS v2 kernel-side integration for Linux 4.14 |
| [`kernel-upgrade-research`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/kernel-upgrade-research) | Experimental | Research | Exploratory work on upgrading Exynos 9825 (Galaxy Note 10) beyond Linux 4.14 (`5.4` / `5.10`) |
| [`oneui8.5`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui8.5) | One UI 8.5 (Android 16) | Legacy / Stable | Previous `Eternal-One-v1` base kernel for Exynos 9825 (Galaxy Note 10) |

## Goals (`oneui9-susfs`)
- Backport/apply **[simonpunk/susfs4ksu](https://gitlab.com/simonpunk/susfs4ksu)** (`kernel-4.14`) kernel patches onto the `oneui9` base
- Enable `CONFIG_KSU_SUSFS` (`SUS_PATH`, `SUS_MOUNT`, `SUS_KSTAT`, `TRY_UMOUNT`, `SPOOF_UNAME`, `HIDE_KSU_SUSFS_SYMBOLS`, `SPOOF_CMDLINE_OR_BOOTCONFIG`, `OPEN_REDIRECT`, `SUS_MAP`, `SUS_MEMFD`) in `arch/arm64/configs/ksu.config`
- Verify clean compilation, boot, module loading, and SuSFS userspace integration on Galaxy Note 10+ (`d2s`)

## Building
```bash
./build.sh -m d2s -k y
```

## Credits & Attribution
This kernel is derived from and gratefully credits:
- **[ExtremeROM / M62-backport](https://github.com/ExtremeXT/M62-backport)** by **@ExtremeXT** and ExtremeROM kernel contributors
- **[EternityROM / Eternal One](https://github.com/ByteKnight-glitch/EternalOne)** project
- **Samsung Open Source** & **OpenELA** (`4.14.356` LTS backports)
- **[sidex15/KernelSU-Next](https://github.com/sidex15/KernelSU-Next)**, **[KernelSU-Next](https://github.com/KernelSU-Next/KernelSU-Next)**, and **[simonpunk/susfs4ksu](https://gitlab.com/simonpunk/susfs4ksu)**

## License
Licensed under the **GNU General Public License v2.0 (GPLv2)** in accordance with the Linux kernel and upstream Samsung / ExtremeROM sources.
