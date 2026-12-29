<h1 align="center">Eternal One Kernel — SuSFS v2.3.0 (`oneui9-susfs`)</h1>

<p align="center">
  <a href="https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/commits/oneui9-susfs"><img loading="lazy" src="https://img.shields.io/github/last-commit/ByteKnight-glitch/EternalOne-Kernel-exynos9820/oneui9-susfs?style=for-the-badge"/></a>
  <img loading="lazy" src="https://img.shields.io/badge/SuSFS-v2.3.0%20Verified-00C853?style=for-the-badge"/>
  <img loading="lazy" src="https://img.shields.io/badge/Linux-4.14.356-2979FF?style=for-the-badge"/>
</p>

<p align="center">Linux <strong>4.14.356</strong> kernel for <strong>Samsung Exynos 9825 (Galaxy Note 10 series)</strong> with <strong>SuSFS v2.3.0</strong> and <strong>sidex15/KernelSU-Next (<code>legacy-susfs-v2</code>)</strong> fully integrated and verified on <strong>Eternal One 9.0 (One UI 9.0 / Android 17)</strong>.</p>

---

## Branches
| Branch | Target | Status | Description |
| :--- | :--- | :--- | :--- |
| [`oneui9`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui9) | One UI 9.0 (Android 17) | **Default** / Stable | Main branch — Android 17 BPF backports + `sidex15/KernelSU-Next` (`legacy-susfs-v2`) + Note 10 CI |
| **`oneui9-susfs`** *(current)* | One UI 9.0 (Android 17) | **Verified** | Full **SuSFS v2.3.0** backport for Linux 4.14.356 + `sidex15/KernelSU-Next` |
| [`kernel-upgrade-research`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/kernel-upgrade-research) | Experimental | Research | Exploratory work on upgrading Exynos 9825 (Galaxy Note 10) beyond Linux 4.14 (`5.4` / `5.10`) |
| [`oneui8.5`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui8.5) | One UI 8.5 (Android 16) | Legacy / Stable | Previous `Eternal-One-v1` base kernel for Exynos 9825 (Galaxy Note 10) |

## Integrated SuSFS v2.3.0 Features (`ksu.config`)
All features below are enabled and verified on **Galaxy Note 10+ (`d2s`)**:
- `CONFIG_KSU_SUSFS=y` (**SuSFS `v2.3.0`** backported to Linux `4.14.356` with 4.14 IDA API compatibility)
- `CONFIG_KSU_SUSFS_SUS_PATH=y` — VFS path & `readdir` hiding (`fs/namei.c`, `fs/readdir.c`)
- `CONFIG_KSU_SUSFS_SUS_MOUNT=y` — Mount ID / group ID & `/proc/mounts` / `mountinfo` / `fdinfo` hiding (`fs/namespace.c`, `fs/proc_namespace.c`, `fs/super.c`, `fs/proc/fd.c`, `fs/notify/fdinfo.c`, `fs/statfs.c`)
- `CONFIG_KSU_SUSFS_SUS_KSTAT=y` — Inode/stat/statfs/maps/fdinfo metadata spoofing (`fs/stat.c`, `fs/statfs.c`, `fs/proc/task_mmu.c`, `fs/proc/fd.c`, `fs/notify/fdinfo.c`)
- `CONFIG_KSU_SUSFS_TRY_UMOUNT=y` — Automatic namespace umounting for non-root apps
- `CONFIG_KSU_SUSFS_SPOOF_UNAME=y` — Kernel release/version spoofing in `SYSCALL_DEFINE1(newuname)` (preserving Android 17 `bpfloader`/`netd` `5.10.236` compat)
- `CONFIG_KSU_SUSFS_SPOOF_CMDLINE_OR_BOOTCONFIG=y` — `/proc/cmdline` spoofing (`fs/proc/cmdline.c`)
- `CONFIG_KSU_SUSFS_HIDE_KSU_SUSFS_SYMBOLS=y` — Hides `ksu_*` and `susfs_*` symbols from `/proc/kallsyms` (`kernel/kallsyms.c`)
- `CONFIG_KSU_SUSFS_OPEN_REDIRECT=y` — Thread-safe `openat` & `/proc/<pid>/fd` / `maps` redirect (`fs/open.c`, `fs/proc/base.c`, `fs/proc/task_mmu.c`)
- `CONFIG_KSU_SUSFS_SUS_MAP=y` — Hides sensitive VMA/pagemap/mem mappings (`fs/proc/task_mmu.c`, `mm/memory.c`)
- `CONFIG_KSU_SUSFS_SUS_MEMFD=y` — `memfd_create` filtering (`mm/shmem.c`)
- **SELinux AVC Log Spoofing** (`security/selinux/avc.c`) & `CONFIG_KSU_SUSFS_ENABLE_LOG=y`

## Usage & Companion Module
1. Flash the compiled kernel ZIP in OrangeFox / TWRP.
2. Install **[KernelSU-Next v3.4.0+](https://github.com/KernelSU-Next/KernelSU-Next/releases)** and the companion **[sidex15/susfs4ksu-module](https://github.com/sidex15/susfs4ksu-module/releases)** to configure SuSFS v2.3.0 from WebUI.

## Building Locally
```bash
git clone --recursive -b oneui9-susfs https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820.git
cd EternalOne-Kernel-exynos9820
./build.sh -m d2s -k y
```
Supported Exynos 9825 Note 10 targets: `d1`, `d1xks`, `d2s`, `d2x`, `d2xks`.

## Credits & Attribution
This kernel is derived from and gratefully credits:
- **[ExtremeROM / M62-backport](https://github.com/ExtremeXT/M62-backport)** by **@ExtremeXT** and ExtremeROM kernel contributors
- **[Eternal One](https://github.com/ByteKnight-glitch/EternalOne)** — companion One UI ROM project
- **EternityROM** — upstream project & contributors
- **Samsung Open Source** & **OpenELA** (`4.14.356` LTS backports)
- **[sidex15](https://github.com/sidex15)** (`KernelSU-Next` `legacy-susfs-v2` & Linux 4.14 SuSFS v2.3.0 backport), **[KernelSU-Next](https://github.com/KernelSU-Next/KernelSU-Next)**, and **[simonpunk/susfs4ksu](https://gitlab.com/simonpunk/susfs4ksu)**

## License
Licensed under the **GNU General Public License v2.0 (GPLv2)** in accordance with the Linux kernel and upstream Samsung / ExtremeROM sources.
