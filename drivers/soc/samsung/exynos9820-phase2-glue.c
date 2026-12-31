#include <linux/percpu.h>
#include <soc/samsung/exynos-cpupm.h>
// SPDX-License-Identifier: GPL-2.0
/*
 * Exynos 9820/9825 Phase 2 glue for Linux 5.10 GKI 2.0 bring-up.
 * All cross-subsystem stubs are marked __weak so real drivers ported in
 * Phase 3/4 (MUIC, CCIC, CPUPM, SYSMMU, ChipID) override them automatically.
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/types.h>
#include <linux/cpumask.h>
#include <linux/soc/samsung/exynos-soc.h>

/* 1. Exynos 9825 SoC info (weak default until exynos-chipid is ported) */
struct exynos_chipid_info exynos_soc_info __weak = {
	.product_id = 0xE9825000,
	.revision = 0x10,
	.main_rev = 1,
	.sub_rev = 0,
};
EXPORT_SYMBOL(exynos_soc_info);

/* 2. Samsung boot/battery command-line flags */
unsigned int lpcharge __weak;
EXPORT_SYMBOL(lpcharge);

unsigned int bootmode __weak;
EXPORT_SYMBOL(bootmode);

int fg_reset __weak;
EXPORT_SYMBOL(fg_reset);

unsigned int temp_control_test __weak;
EXPORT_SYMBOL(temp_control_test);

unsigned int charging_night_mode __weak;
EXPORT_SYMBOL(charging_night_mode);

static int __init exynos_parse_lpcharge(char *str)
{
	if (str && !strcmp(str, "charger"))
		lpcharge = 1;
	return 1;
}
__setup("androidboot.mode=", exynos_parse_lpcharge);

/* 3. CPUFreq ACME / EMS freqvar globals */
unsigned int default_freqvar_ifactor[8] __weak = { 1, 1, 1, 1, 1, 1, 1, 1 };
EXPORT_SYMBOL(default_freqvar_ifactor);

DEFINE_PER_CPU(struct freqvariant_idlefactor, fv_ifactor);
EXPORT_SYMBOL(fv_ifactor);

/* 4. Exynos CPUPM / CPUHP weak stubs */
void __weak disable_power_mode(int cpu, int type) {}
EXPORT_SYMBOL(disable_power_mode);

void __weak enable_power_mode(int cpu, int type) {}
EXPORT_SYMBOL(enable_power_mode);

int __weak exynos_cpuhp_register(char *name, struct cpumask mask, int type)
{
	return 0;
}
EXPORT_SYMBOL(exynos_cpuhp_register);

/* 5. Exynos SYSMMU TLB invalidate weak stub (until Phase 3/4 exynos-iommu) */
void __weak exynos_sysmmu_tlb_invalidate(void *domain, dma_addr_t iova, size_t size) {}
EXPORT_SYMBOL(exynos_sysmmu_tlb_invalidate);

/* 6. S2MPS19 / S2MPS20 powermeter weak stubs */
void __weak s2mps19_powermeter_init(void *iodev) {}
EXPORT_SYMBOL(s2mps19_powermeter_init);

void __weak s2mps19_powermeter_deinit(void *iodev) {}
EXPORT_SYMBOL(s2mps19_powermeter_deinit);

void __weak s2mps20_powermeter_init(void *iodev) {}
EXPORT_SYMBOL(s2mps20_powermeter_init);

void __weak s2mps20_powermeter_deinit(void *iodev) {}
EXPORT_SYMBOL(s2mps20_powermeter_deinit);

/* 7. MAX77705 CCIC / MUIC weak stubs (overridden when MUIC/CCIC ported in Phase 3) */
void __weak select_pdo(int num) {}
EXPORT_SYMBOL(select_pdo);

int __weak muic_afc_set_voltage(int voltage) { return 0; }
EXPORT_SYMBOL(muic_afc_set_voltage);

int __weak muic_hv_charger_disable(bool en) { return 0; }
EXPORT_SYMBOL(muic_hv_charger_disable);

int __weak muic_hv_charger_init(void) { return 0; }
EXPORT_SYMBOL(muic_hv_charger_init);

void __weak max77705_set_fw_noautoibus(int enable) {}
EXPORT_SYMBOL(max77705_set_fw_noautoibus);

void __weak max77705_usbc_icurr(u8 curr) {}
EXPORT_SYMBOL(max77705_usbc_icurr);

/* 8. Phase 3 weak stubs: PMUCAL CP (modem power), Exynos PCIe, & DHD platform glue */
#include <linux/ioport.h>
#include <linux/wlan_plat.h>

int __weak cal_cp_status(void) { return 0; }
EXPORT_SYMBOL(cal_cp_status);
int __weak cal_cp_init(void) { return 0; }
EXPORT_SYMBOL(cal_cp_init);
int __weak cal_cp_reset_release(void) { return 0; }
EXPORT_SYMBOL(cal_cp_reset_release);
int __weak cal_cp_reset_assert(void) { return 0; }
EXPORT_SYMBOL(cal_cp_reset_assert);
void __weak cal_cp_enable_dump_pc_no_pg(void) {}
EXPORT_SYMBOL(cal_cp_enable_dump_pc_no_pg);
void __weak cal_cp_disable_dump_pc_no_pg(void) {}
EXPORT_SYMBOL(cal_cp_disable_dump_pc_no_pg);

#ifndef CONFIG_PCI_EXYNOS
int __weak exynos_pcie_l1_exit(int ch_num) { return 0; }
EXPORT_SYMBOL(exynos_pcie_l1_exit);
void __weak exynos_pcie_pm_suspend(int ch_num) {}
EXPORT_SYMBOL(exynos_pcie_pm_suspend);
int __weak exynos_pcie_pm_resume(int ch_num) { return 0; }
EXPORT_SYMBOL(exynos_pcie_pm_resume);
int __weak exynos_pcie_register_event(void *reg) { return 0; }
EXPORT_SYMBOL(exynos_pcie_register_event);
int __weak exynos_pcie_deregister_event(void *reg) { return 0; }
EXPORT_SYMBOL(exynos_pcie_deregister_event);
#endif

#ifndef CONFIG_BCM4375
struct resource dhd_wlan_resources __weak;
EXPORT_SYMBOL(dhd_wlan_resources);
struct wifi_platform_data dhd_wlan_control __weak;
EXPORT_SYMBOL(dhd_wlan_control);
int __weak dhd_get_wlan_oob_gpio(void) { return -1; }
EXPORT_SYMBOL(dhd_get_wlan_oob_gpio);
#endif


int exynos_pm_register_notifier(struct notifier_block *nb)
{
	return 0;
}
EXPORT_SYMBOL_GPL(exynos_pm_register_notifier);

int __weak exynos_pm_unregister_notifier(struct notifier_block *nb) { return 0; }
EXPORT_SYMBOL_GPL(exynos_pm_unregister_notifier);
int __weak exynos_cpuhp_request(char *name, struct cpumask mask, int type) { return 0; }
EXPORT_SYMBOL_GPL(exynos_cpuhp_request);
