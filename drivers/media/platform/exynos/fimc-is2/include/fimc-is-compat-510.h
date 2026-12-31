#ifndef _FIMC_IS_COMPAT_510_H_
#define _FIMC_IS_COMPAT_510_H_

#include <linux/time.h>
#include <linux/time64.h>
#include <linux/ktime.h>
#include <linux/io.h>
#include <linux/printk.h>
#include <linux/interrupt.h>
#include <linux/scatterlist.h>
#include <asm/neon.h>
#include <asm/simd.h>
#include <soc/samsung/exynos_pm_qos_compat.h>

#ifndef __FIMC_IS_TIMEVAL_DEFINED
#define __FIMC_IS_TIMEVAL_DEFINED
struct timeval {
	__kernel_old_time_t tv_sec;
	__kernel_suseconds_t tv_usec;
};
struct timespec {
	__kernel_old_time_t tv_sec;
	long tv_nsec;
};
static inline void do_gettimeofday(struct timeval *tv)
{
	struct timespec64 ts;
	ktime_get_real_ts64(&ts);
	tv->tv_sec = ts.tv_sec;
	tv->tv_usec = ts.tv_nsec / 1000;
}
#endif

#ifndef ioremap_nocache
#define ioremap_nocache ioremap
#endif
#ifndef devm_ioremap_nocache
#define devm_ioremap_nocache devm_ioremap
#endif
#ifndef pr_warning
#define pr_warning pr_warn
#endif
#ifndef VFL_TYPE_GRABBER
#define VFL_TYPE_GRABBER VFL_TYPE_VIDEO
#endif
#ifndef IRQF_GIC_MULTI_TARGET
#define IRQF_GIC_MULTI_TARGET 0
#endif

/* FPSIMD helpers for Samsung DDK/RTA binary libraries */
static inline void fpsimd_set_task_using(struct task_struct *t) { (void)t; }
static inline void fpsimd_clr_task_using(struct task_struct *t) { (void)t; }
static inline void fpsimd_get(void)
{
	if (!in_interrupt() && may_use_simd())
		kernel_neon_begin();
}
static inline void fpsimd_put(void)
{
	if (!in_interrupt() && may_use_simd())
		kernel_neon_end();
}


#include <linux/pinctrl/consumer.h>
#include <linux/stat.h>
#include <linux/vmalloc.h>

static inline struct timeval ktime_to_timeval(const ktime_t kt)
{
	struct timespec64 ts = ktime_to_timespec64(kt);
	struct timeval tv = { .tv_sec = ts.tv_sec, .tv_usec = ts.tv_nsec / 1000 };
	return tv;
}
static inline struct timespec ktime_to_timespec(const ktime_t kt)
{
	struct timespec64 ts64 = ktime_to_timespec64(kt);
	struct timespec ts = { .tv_sec = ts64.tv_sec, .tv_nsec = ts64.tv_nsec };
	return ts;
}
static inline void ktime_get_ts(struct timespec *ts)
{
	struct timespec64 ts64;
	ktime_get_ts64(&ts64);
	ts->tv_sec = ts64.tv_sec;
	ts->tv_nsec = ts64.tv_nsec;
}
#ifndef kzfree
#define kzfree(p) kfree_sensitive(p)
#endif
#ifndef KSTAT_QUERY_FLAGS
#define KSTAT_QUERY_FLAGS AT_STATX_SYNC_AS_STAT
#endif
#ifndef SO_SNDTIMEO
#define SO_SNDTIMEO SO_SNDTIMEO_OLD
#endif
#ifndef SO_RCVTIMEO
#define SO_RCVTIMEO SO_RCVTIMEO_OLD
#endif
#ifndef ion_iovmm_unmap_attr
#define ion_iovmm_unmap_attr(att, iova, attr) ion_iovmm_unmap(att, iova)
#endif
static inline int map_vm_area(struct vm_struct *area, pgprot_t prot, struct page **pages)
{
	int ret = map_kernel_range_noflush((unsigned long)area->addr, area->size, prot, pages);
	return ret < 0 ? ret : 0;
}

#endif /* _FIMC_IS_COMPAT_510_H_ */
