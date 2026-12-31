# SPDX-License-Identifier: GPL-2.0

obj-$(CONFIG_EXYNOS_ASV_ARM)	+= exynos5422-asv.o

obj-$(CONFIG_EXYNOS_CHIPID)	+= exynos-chipid.o exynos-asv.o
obj-$(CONFIG_EXYNOS_PMU)	+= exynos-pmu.o

obj-$(CONFIG_EXYNOS_PMU_ARM_DRIVERS)	+= exynos3250-pmu.o exynos4-pmu.o \
					exynos5250-pmu.o exynos5420-pmu.o
obj-$(CONFIG_EXYNOS_PM_DOMAINS) += pm_domains.o
obj-$(CONFIG_EXYNOS_REGULATOR_COUPLER) += exynos-regulator-coupler.o

obj-$(CONFIG_SAMSUNG_PM_CHECK)	+= s3c-pm-check.o
obj-$(CONFIG_SAMSUNG_PM_DEBUG)	+= s3c-pm-debug.o
obj-$(CONFIG_CAL_IF) += cal-if/
obj-$(CONFIG_SOC_EXYNOS9820) += exynos9820-pmu-smc.o
obj-$(CONFIG_SOC_EXYNOS9820) += ect_parser.o
obj-$(CONFIG_SOC_EXYNOS9820) += sec_class.o
obj-$(CONFIG_EXYNOS_ACPM) += acpm/
obj-$(CONFIG_SOC_EXYNOS9820) += exynos9820-phase2-glue.o
obj-$(CONFIG_SOC_EXYNOS9820) += exynos9820-earlylog.o

obj-$(CONFIG_USI_V2) += usi_v2.o

obj-$(CONFIG_EXYNOS_DVFS_MANAGER)	+= exynos-dm.o

obj-$(CONFIG_SOC_EXYNOS9820)	+= exynos_pm_qos.o

obj-$(CONFIG_SOC_EXYNOS9820) += exynos9820-reboot.o
