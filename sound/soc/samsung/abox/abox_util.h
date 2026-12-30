/* sound/soc/samsung/abox/abox_util.h
 *
 * ALSA SoC - Samsung Abox utility
 *
 * Copyright (c) 2016 Samsung Electronics Co. Ltd.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */

#ifndef __SND_SOC_ABOX_UTIL_H
#define __SND_SOC_ABOX_UTIL_H

#include <sound/pcm.h>
#include <linux/firmware.h>

/**
 * ioremap to virtual address but not request
 * @param[in]	pdev		pointer to platform device structure
 * @param[in]	name		name of resource
 * @param[out]	phys_addr	physical address of the resource
 * @param[out]	size		size of the resource
 * @return	virtual address
 */
extern void __iomem *devm_get_ioremap(struct platform_device *pdev,
		const char *name, phys_addr_t *phys_addr, size_t *size);

/**
 * Request memory resource and map to virtual address
 * @param[in]	pdev		pointer to platform device structure
 * @param[in]	name		name of resource
 * @param[out]	phys_addr	physical address of the resource
 * @param[out]	size		size of the resource
 * @return	virtual address
 */
extern void __iomem *devm_get_request_ioremap(struct platform_device *pdev,
		const char *name, phys_addr_t *phys_addr, size_t *size);

/**
 * Request clock and prepare
 * @param[in]	pdev		pointer to platform device structure
 * @param[in]	name		name of clock
 * @return	pointer to clock
 */
extern struct clk *devm_clk_get_and_prepare(struct platform_device *pdev,
		const char *name);

/**
 * Read single long physical address (sleeping function)
 * @param[in]	addr		physical address
 * @return	value of the physical address
 */
extern u32 readl_phys(phys_addr_t addr);

/**
 * Write single long physical address (sleeping function)
 * @param[in]	val		value
 * @param[in]	addr		physical address
 */
extern void writel_phys(unsigned int val, phys_addr_t addr);

/**
 * Atomically increments @v, if @v was @r, set to 0.
 * @param[in]	v		pointer of type atomic_t
 * @param[in]	r		maximum range of @v.
 * @return	Returns old value
 */
static inline int atomic_inc_unless_in_range(atomic_t *v, int r)
{
	int ret;

	while ((ret = atomic_fetch_add_unless(v, 1, r)) == r) {
		ret = atomic_cmpxchg(v, r, 0);
		if (ret == r)
			break;
	}

	return ret;
}

/**
 * Atomically decrements @v, if @v was 0, set to @r.
 * @param[in]	v		pointer of type atomic_t
 * @param[in]	r		maximum range of @v.
 * @return	Returns old value
 */
static inline int atomic_dec_unless_in_range(atomic_t *v, int r)
{
	int ret;

	while ((ret = atomic_fetch_add_unless(v, -1, 0)) == 0) {
		ret = atomic_cmpxchg(v, 0, r);
		if (ret == 0)
			break;
	}

	return ret;
}

/**
 * Check whether the GIC is secure (sleeping function)
 * @return	true if the GIC is secure, false on otherwise
 */
extern bool is_secure_gic(void);

/**
 * Get SNDRV_PCM_FMTBIT_* within width_min and width_max.
 * @param[in]	width_min	minimum bit width
 * @param[in]	width_max	maximum bit width
 * @return	Bitwise and of SNDRV_PCM_FMTBIT_*
 */
extern u64 width_range_to_bits(unsigned int width_min,
		unsigned int width_max);

/**
 * Get character from substream direction
 * @param[in]	substream	substream
 * @return	'p' if direction is playback. 'c' if not.
 */
extern char substream_to_char(struct snd_pcm_substream *substream);

/**
 * Get property value with samsung, prefix
 * @param[in]	dev		pointer to device invoking this API
 * @param[in]	np		device node
 * @param[in]	propname	name of the property
 * @param[out]	out_value	pointer to return value
 * @return	error code
 */
extern int of_samsung_property_read_u32(struct device *dev,
		const struct device_node *np,
		const char *propname, u32 *out_value);

/**
 * Get property value with samsung, prefix
 * @param[in]	dev		pointer to device invoking this API
 * @param[in]	np		device node
 * @param[in]	propname	name of the property
 * @param[out]	out_values	pointer to return value
 * @param[in]	sz		number of array elements to read
 * @return	error code
 */
extern int of_samsung_property_read_u32_array(struct device *dev,
		const struct device_node *np,
		const char *propname, u32 *out_values, size_t sz);

/**
 * Get property value with samsung, prefix
 * @param[in]	dev		pointer to device invoking this API
 * @param[in]	np		device node
 * @param[in]	propname	name of the property
 * @param[out]	out_string	pointer to return value
 * @return	error code
 */
extern int of_samsung_property_read_string(struct device *dev,
		const struct device_node *np,
		const char *propname, const char **out_string);
/**
 * simple callback for request_firmware_nowait
 * @param[in]	fw		requested firmware
 * @param[in]	context		it should be const struct firmware **p_firmware
 */
extern void cache_firmware_simple(const struct firmware *fw, void *context);


#include <sound/soc.h>
#include <linux/pm_wakeup.h>
static inline int abox_cmpnt_read3(struct snd_soc_component *cmpnt, unsigned int reg, unsigned int *val)
{
	*val = snd_soc_component_read(cmpnt, reg);
	return 0;
}
static inline int snd_soc_dapm_connected_output_ep(struct snd_soc_dapm_widget *w, struct list_head *list) { return 0; }
static inline int snd_soc_dapm_connected_input_ep(struct snd_soc_dapm_widget *w, struct list_head *list) { return 0; }
#ifndef wakeup_source_init
static inline void abox_wakeup_source_init(struct wakeup_source *ws, const char *name)
{
	memset(ws, 0, sizeof(*ws));
	ws->name = name;
	wakeup_source_add(ws);
}
static inline void abox_wakeup_source_trash(struct wakeup_source *ws)
{
	wakeup_source_remove(ws);
}
#define wakeup_source_init(ws, name) abox_wakeup_source_init(ws, name)
#define wakeup_source_trash(ws) abox_wakeup_source_trash(ws)
#endif


static inline struct snd_soc_component *abox_rtd_to_cmpnt(struct snd_soc_pcm_runtime *rtd)
{
	struct snd_soc_component *cmpnt;
	int i;
	for_each_rtd_components(rtd, i, cmpnt) {
		if (cmpnt->driver && (cmpnt->driver->open || cmpnt->driver->compress_ops))
			return cmpnt;
	}
	return rtd->num_components ? rtd->components[0] : NULL;
}

#endif /* __SND_SOC_ABOX_UTIL_H */
