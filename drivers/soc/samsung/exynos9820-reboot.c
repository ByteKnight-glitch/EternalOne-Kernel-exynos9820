// SPDX-License-Identifier: GPL-2.0
/*
 * Exynos 9820/9825 Samsung Reboot & Power-Off Driver for Linux 5.10 GKI
 *
 * Writes Samsung bootloader reboot reason to EXYNOS_PMU_INFORM2/3 and
 * triggers Exynos 9820/9825 hardware reset via ACPM + PMU SWRESET (0x3A00)
 * and power-off via PS_HOLD_CONTROL (0x030C).
 */

#include <linux/delay.h>
#include <linux/gpio.h>
#include <linux/input.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/pm.h>
#include <linux/power_supply.h>
#include <linux/reboot.h>
#include <linux/string.h>

#include <soc/samsung/exynos-pmu.h>
#ifdef CONFIG_EXYNOS_ACPM
#include <soc/samsung/acpm_ipc_ctrl.h>
#endif

#define EXYNOS_PMU_PS_HOLD_CONTROL	0x030C
#define EXYNOS_PMU_RST_STAT		0x0404
#define EXYNOS_PMU_INFORM2		0x0808
#define EXYNOS_PMU_INFORM3		0x080C
#define EXYNOS_PMU_SYSIP_DAT0		0x0810
#define EXYNOS_PMU_SWRESET		0x3A00
#define SWRESET_TRIGGER			BIT(1)

#define SEC_REBOOT_END_OFFSET		16
#define SEC_REBOOT_NORMAL		0x4E
#define SEC_REBOOT_LPM			0x70

#define SEC_RESET_REASON_PREFIX		0x12345670
#define SEC_RESET_SET_PREFIX		0xabc00000

#define SEC_RESET_REASON_UNKNOWN	(SEC_RESET_REASON_PREFIX | 0x0)
#define SEC_RESET_REASON_DOWNLOAD	(SEC_RESET_REASON_PREFIX | 0x1)
#define SEC_RESET_REASON_UPLOAD		(SEC_RESET_REASON_PREFIX | 0x2)
#define SEC_RESET_REASON_CHARGING	(SEC_RESET_REASON_PREFIX | 0x3)
#define SEC_RESET_REASON_RECOVERY	(SEC_RESET_REASON_PREFIX | 0x4)
#define SEC_RESET_REASON_FOTA		(SEC_RESET_REASON_PREFIX | 0x5)
#define SEC_RESET_REASON_FOTA_BL	(SEC_RESET_REASON_PREFIX | 0x6)
#define SEC_RESET_REASON_SECURE		(SEC_RESET_REASON_PREFIX | 0x7)
#define SEC_RESET_REASON_FWUP		(SEC_RESET_REASON_PREFIX | 0x9)
#define SEC_RESET_REASON_EM_FUSE	(SEC_RESET_REASON_PREFIX | 0xa)
#define SEC_RESET_REASON_BOOTLOADER	(SEC_RESET_REASON_PREFIX | 0xd)
#define SEC_RESET_REASON_EMERGENCY	0x0

#define REBOOT_MODE_FASTBOOT		0xFC
#define REBOOT_MODE_RECOVERY		0xFF
#define REBOOT_MODE_CHARGE		0x0A

static void sec_set_reboot_magic(int magic, int offset, int mask)
{
	u32 tmp = 0;

	exynos_pmu_read(EXYNOS_PMU_INFORM2, &tmp);
	mask <<= offset;
	tmp &= ~mask;
	tmp |= (magic << offset);
	exynos_pmu_write(EXYNOS_PMU_INFORM2, tmp);
}

static void exynos9820_hw_reset(const char *cmd)
{
#ifdef CONFIG_EXYNOS_ACPM
	exynos_acpm_reboot();
#endif
	if (cmd) {
		if (!strcmp(cmd, "charge"))
			exynos_pmu_write(EXYNOS_PMU_SYSIP_DAT0, REBOOT_MODE_CHARGE);
		else if (!strcmp(cmd, "bootloader") || !strcmp(cmd, "bl") ||
			 !strcmp(cmd, "fastboot") || !strcmp(cmd, "fb"))
			exynos_pmu_write(EXYNOS_PMU_SYSIP_DAT0, REBOOT_MODE_FASTBOOT);
		else if (!strncmp(cmd, "recovery", 8))
			exynos_pmu_write(EXYNOS_PMU_SYSIP_DAT0, REBOOT_MODE_RECOVERY);
	}

	exynos_pmu_write(EXYNOS_PMU_RST_STAT, 0);
	pr_emerg("%s: Exynos 9820/9825 SoC SWRESET now\n", __func__);
	exynos_pmu_write(EXYNOS_PMU_SWRESET, SWRESET_TRIGGER);

	while (1)
		wfi();
}

static int exynos9820_restart_handler(struct notifier_block *nb,
				      unsigned long mode, void *cmd_ptr)
{
	const char *cmd = (const char *)cmd_ptr;

	local_irq_disable();
	pr_emerg("%s: mode=%lu cmd=%s\n", __func__, mode, cmd ? cmd : "(null)");

	sec_set_reboot_magic(SEC_REBOOT_NORMAL, SEC_REBOOT_END_OFFSET, 0xFF);

	if (cmd) {
		if (!strcmp(cmd, "recovery-update"))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_FOTA);
		else if (!strcmp(cmd, "fota_bl"))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_FOTA_BL);
		else if (!strncmp(cmd, "recovery", 8))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_RECOVERY);
		else if (!strcmp(cmd, "download"))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_DOWNLOAD);
		else if (!strcmp(cmd, "bootloader"))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_BOOTLOADER);
		else if (!strcmp(cmd, "upload"))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_UPLOAD);
		else if (!strcmp(cmd, "secure"))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_SECURE);
		else if (!strcmp(cmd, "fwup"))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_FWUP);
		else if (!strcmp(cmd, "em_mode_force_user"))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_EM_FUSE);
		else if (!strncmp(cmd, "emergency", 9))
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_EMERGENCY);
		else if (!strncmp(cmd, "panic", 5))
			; /* preserve panic inform */
		else
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_UNKNOWN);
	} else {
		exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_UNKNOWN);
	}

	exynos9820_hw_reset(cmd);
	return NOTIFY_DONE;
}

static struct notifier_block exynos9820_restart_nb = {
	.notifier_call = exynos9820_restart_handler,
	.priority = 255,
};

static void exynos9820_power_off(void)
{
	int poweroff_try = 0;
	int powerkey_gpio = -1;
	struct device_node *np, *pp;

	np = of_find_node_by_path("/gpio_keys");
	if (np) {
		for_each_child_of_node(np, pp) {
			u32 keycode = 0;

			if (!of_find_property(pp, "gpios", NULL))
				continue;
			of_property_read_u32(pp, "linux,code", &keycode);
			if (keycode == KEY_POWER) {
				powerkey_gpio = of_get_gpio(pp, 0);
				of_node_put(pp);
				break;
			}
		}
		of_node_put(np);
	}

	local_irq_disable();
	sec_set_reboot_magic(SEC_REBOOT_LPM, SEC_REBOOT_END_OFFSET, 0xFF);

	while (1) {
		if (poweroff_try >= 5) {
			exynos_pmu_write(EXYNOS_PMU_INFORM3, SEC_RESET_REASON_UNKNOWN);
			pr_emerg("%s: power off failed(%d), rebooting!\n",
				 __func__, poweroff_try);
			exynos9820_hw_reset("sw reset");
		}

		if (powerkey_gpio < 0 || gpio_get_value(powerkey_gpio)) {
#ifdef CONFIG_EXYNOS_ACPM
			exynos_acpm_reboot();
#endif
			pr_emerg("%s: set PS_HOLD low\n", __func__);
			exynos_pmu_update(EXYNOS_PMU_PS_HOLD_CONTROL, BIT(8), 0);
			++poweroff_try;
		} else {
			pr_info("%s: waiting for power key release\n", __func__);
		}
		mdelay(1000);
	}
}

static int __init exynos9820_reboot_init(void)
{
	int ret;

	ret = register_restart_handler(&exynos9820_restart_nb);
	if (ret)
		pr_err("%s: failed to register restart handler: %d\n", __func__, ret);
	else
		pr_info("%s: registered Exynos 9820/9825 Samsung restart handler (prio=255)\n",
			__func__);

	pm_power_off = exynos9820_power_off;
	return ret;
}
subsys_initcall(exynos9820_reboot_init);
