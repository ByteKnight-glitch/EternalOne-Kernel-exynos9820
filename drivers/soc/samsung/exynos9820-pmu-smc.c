// SPDX-License-Identifier: GPL-2.0
/*
 * Minimal Exynos 9820/9825 PMU regmap + ARM64 SMCCC bridge for Linux 5.10 GKI Phase 0.
 */
#include <linux/arm-smccc.h>
#include <linux/export.h>
#include <linux/mfd/syscon.h>
#include <linux/of.h>
#include <linux/regmap.h>
#include <linux/smc.h>
#include <soc/samsung/exynos-el3_mon.h>
#include <soc/samsung/exynos-pmu.h>

static struct regmap *pmu_regmap;

static struct regmap *exynos9820_get_pmu_regmap(void)
{
	if (!pmu_regmap) {
		struct regmap *rm = syscon_regmap_lookup_by_compatible("samsung,exynos9820-pmu");
		if (!IS_ERR(rm))
			pmu_regmap = rm;
	}
	return pmu_regmap;
}

int exynos_pmu_read(unsigned int offset, unsigned int *val)
{
	struct regmap *rm = exynos9820_get_pmu_regmap();
	if (!rm)
		return -ENODEV;
	return regmap_read(rm, offset, val);
}
EXPORT_SYMBOL_GPL(exynos_pmu_read);

int exynos_pmu_write(unsigned int offset, unsigned int val)
{
	struct regmap *rm = exynos9820_get_pmu_regmap();
	if (!rm)
		return -ENODEV;
	return regmap_write(rm, offset, val);
}
EXPORT_SYMBOL_GPL(exynos_pmu_write);

int exynos_pmu_update(unsigned int offset, unsigned int mask, unsigned int val)
{
	struct regmap *rm = exynos9820_get_pmu_regmap();
	if (!rm)
		return -ENODEV;
	return regmap_update_bits(rm, offset, mask, val);
}
EXPORT_SYMBOL_GPL(exynos_pmu_update);

int exynos_smc(unsigned long cmd, unsigned long arg0,
	       unsigned long arg1, unsigned long arg2)
{
	struct arm_smccc_res res;
	arm_smccc_smc(cmd, arg0, arg1, arg2, 0, 0, 0, 0, &res);
	return (int)res.a0;
}
EXPORT_SYMBOL_GPL(exynos_smc);

int exynos_smc_readsfr(unsigned long addr, unsigned long *val)
{
	struct arm_smccc_res res;
	arm_smccc_smc(SMC_CMD_REG, SMC_REG_ID_SFR_R(addr), 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 == 0 && val)
		*val = res.a2;
	return (int)res.a0;
}
EXPORT_SYMBOL_GPL(exynos_smc_readsfr);

int exynos_pd_tz_save(unsigned int addr)
{
	return exynos_smc(SMC_CMD_PREAPRE_PD_ONOFF, EXYNOS_GET_IN_PD_DOWN, addr, RUNTIME_PM_TZPC_GROUP);
}
EXPORT_SYMBOL_GPL(exynos_pd_tz_save);

int exynos_pd_tz_restore(unsigned int addr)
{
	return exynos_smc(SMC_CMD_PREAPRE_PD_ONOFF, EXYNOS_WAKEUP_PD_DOWN, addr, RUNTIME_PM_TZPC_GROUP);
}
EXPORT_SYMBOL_GPL(exynos_pd_tz_restore);

/* Phase 1 idle-ip stubs (replaced by exynos-cpupm in Phase 2) */
int exynos_get_idle_ip_index(const char *ip_name)
{
	return 0;
}
EXPORT_SYMBOL_GPL(exynos_get_idle_ip_index);

void exynos_update_ip_idle_status(int index, int idle)
{
}
EXPORT_SYMBOL_GPL(exynos_update_ip_idle_status);
