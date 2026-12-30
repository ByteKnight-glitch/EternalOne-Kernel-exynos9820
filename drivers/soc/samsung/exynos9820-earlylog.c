// SPDX-License-Identifier: GPL-2.0
/*
 * Mirrors Linux 5.10 early breadcrumbs & full printk() (loglevel=15 +
 * initcall_debug) into 0xFDA10000 (DSS_LOG_KERNEL_ADDR + 1MB, 512 KB)
 * with explicit ARM64 `dc civac` cache flushes on every write so even
 * a hard lockup leaves the exact last line in DRAM for OrangeFox /proc/last_kmsg.
 */
#include <linux/console.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/printk.h>
#include <linux/string.h>
#include <asm/early_ioremap.h>
#include <dt-bindings/soc/samsung/debug-snapshot-table.h>

#define EARLYLOG_BASE	(DSS_LOG_KERNEL_ADDR + 0x100000)
#define EARLYLOG_SIZE	(512 * 1024)

static char *dss_klog_base;
static size_t dss_klog_pos = 256;
static size_t dss_mark_pos = 16;

static inline void dss_flush_range(const void *addr, size_t len)
{
	unsigned long start = (unsigned long)addr & ~63UL;
	unsigned long end = (unsigned long)addr + len;

	while (start < end) {
		asm volatile("dc civac, %0" :: "r"(start) : "memory");
		start += 64;
	}
	asm volatile("dsb sy" ::: "memory");
}

void __init exynos_earlylog_mark(const char *tag)
{
	char *p;
	size_t len = strlen(tag);

	if (dss_mark_pos + len >= 256)
		return;

	p = early_memremap(EARLYLOG_BASE, PAGE_SIZE);
	if (!p)
		return;

	memcpy(p + dss_mark_pos, tag, len);
	dss_flush_range(p + dss_mark_pos, len);
	dss_mark_pos += len;
	early_memunmap(p, PAGE_SIZE);
}

static void exynos_earlylog_write(struct console *con, const char *s, unsigned int n)
{
	unsigned int i;
	size_t start_pos;

	if (!dss_klog_base || !n)
		return;

	start_pos = dss_klog_pos;
	for (i = 0; i < n; i++) {
		dss_klog_base[dss_klog_pos++] = s[i];
		if (dss_klog_pos >= EARLYLOG_SIZE) {
			dss_flush_range(dss_klog_base + start_pos, EARLYLOG_SIZE - start_pos);
			dss_klog_pos = 160 * 1024;
			start_pos = 160 * 1024;
		}
	}
	if (dss_klog_pos > start_pos)
		dss_flush_range(dss_klog_base + start_pos, dss_klog_pos - start_pos);
}

static struct console exynos_earlylog_console = {
	.name	= "exynos_dss",
	.write	= exynos_earlylog_write,
	.flags	= CON_PRINTBUFFER | CON_ENABLED | CON_ANYTIME,
	.index	= -1,
};

static int __init exynos_earlylog_init(void)
{
	dss_klog_base = memremap(EARLYLOG_BASE, EARLYLOG_SIZE, MEMREMAP_WC);
	if (!dss_klog_base)
		dss_klog_base = memremap(EARLYLOG_BASE, EARLYLOG_SIZE, MEMREMAP_WB);
	if (!dss_klog_base) {
		exynos_earlylog_mark("E:MEMREMAP_FAIL\n");
		return -ENOMEM;
	}

	memset(dss_klog_base + 256, 0, EARLYLOG_SIZE - 256);
	dss_flush_range(dss_klog_base + 256, EARLYLOG_SIZE - 256);
	dss_klog_pos = 256;

	/* Force full kernel loglevel and initcall_debug regardless of S-Boot cmdline */
	console_loglevel = 15;
	initcall_debug = true;

	register_console(&exynos_earlylog_console);
	pr_emerg("exynos9820-earlylog: active at 0x%lx (%u bytes, loglevel=15, initcall_debug=1)\n",
		 (unsigned long)EARLYLOG_BASE, EARLYLOG_SIZE);
	return 0;
}
console_initcall(exynos_earlylog_init);
