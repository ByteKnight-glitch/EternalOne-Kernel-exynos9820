<h1 align="center">Eternal One Kernel (Exynos 9820 / 9825)</h1>

<p align="center">
  <a href="https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/commits/oneui8.5"><img loading="lazy" src="https://img.shields.io/github/last-commit/ByteKnight-glitch/EternalOne-Kernel-exynos9820/oneui8.5?style=for-the-badge"/></a>
</p>

<p align="center">Linux <strong>4.14.356</strong> base kernel for <strong>Samsung Exynos 9820 / 9825</strong> devices (Galaxy S10 / Note 10 series), powering <strong>Eternal One (One UI 8.5 / Android 16)</strong>.</p>

---

## Branches
| Branch | Target | Status | Description |
| :--- | :--- | :--- | :--- |
| [`oneui9`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui9) | One UI 9.0 (Android 17) | **Default** / Stable | Main branch — Android 17 BPF backports + `sidex15/KernelSU-Next` (`legacy-susfs-v2`) + Note 10 CI |
| [`oneui9-susfs`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/oneui9-susfs) | One UI 9.0 (Android 17) | WIP | SuSFS v2 kernel-side integration for Linux 4.14 |
| [`kernel-upgrade-research`](https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820/tree/kernel-upgrade-research) | Experimental | Research | Exploratory work on upgrading Exynos 9820 / 9825 beyond Linux 4.14 (`5.4` / `5.10`) |
| **`oneui8.5`** *(current)* | One UI 8.5 (Android 16) | Legacy / Stable | Previous `Eternal-One-v1` base kernel for Exynos 9820 / 9825 |

## Supported Devices
- **Galaxy Note 10 series (Exynos 9825):** `d1` (SM-N970F), `d1xks` (SM-N971N), `d2s` (SM-N975F), `d2x` (SM-N976B), `d2xks` (SM-N976N)
- **Galaxy S10 series (Exynos 9820):** `beyond0lte` (SM-G970F), `beyond1lte` (SM-G973F), `beyond2lte` (SM-G975F), `beyondx` (SM-G977B)

## Building
```bash
git clone --recursive -b oneui8.5 https://github.com/ByteKnight-glitch/EternalOne-Kernel-exynos9820.git
cd EternalOne-Kernel-exynos9820
./build.sh -m d2s -k y
```
Output images (`boot.img`, `dtb.img`, `dtbo.img`) and flashable zip are generated under `build/out/<model>/`.

## Credits & Attribution
This kernel is derived from and gratefully credits:
- **[ExtremeROM / M62-backport](https://github.com/ExtremeXT/M62-backport)** by **@ExtremeXT** and ExtremeROM kernel contributors
- **[EternityROM / Eternal One](https://github.com/ByteKnight-glitch/EternalOne)** project
- **Samsung Open Source** & **OpenELA** (`4.14.356` LTS backports)
- **[KernelSU-Next](https://github.com/KernelSU-Next/KernelSU-Next)**

## License
Licensed under the **GNU General Public License v2.0 (GPLv2)** in accordance with the Linux kernel and upstream Samsung / ExtremeROM sources.
