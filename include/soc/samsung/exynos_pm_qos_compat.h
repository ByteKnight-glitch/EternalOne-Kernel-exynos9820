#ifndef _EXYNOS_PM_QOS_COMPAT_H_
#define _EXYNOS_PM_QOS_COMPAT_H_

#include <linux/pm_qos.h>
#include <linux/notifier.h>
#include <linux/limits.h>

#ifndef PM_QOS_DISPLAY_THROUGHPUT
/* Exact 4.14 Exynos9820 enum numbering so DT pm_qos-min/max-class integers match! */
enum exynos_pm_qos_class {
	PM_QOS_CPU_DMA_LATENCY_COMPAT = 1,
	PM_QOS_NETWORK_LATENCY = 2,
	PM_QOS_CLUSTER0_FREQ_MIN = 3,
	PM_QOS_CLUSTER0_FREQ_MAX = 4,
	PM_QOS_CLUSTER1_FREQ_MIN = 5,
	PM_QOS_CLUSTER1_FREQ_MAX = 6,
	PM_QOS_CLUSTER2_FREQ_MIN = 7,
	PM_QOS_CLUSTER2_FREQ_MAX = 8,
	PM_QOS_CPU_ONLINE_MIN = 9,
	PM_QOS_CPU_ONLINE_MAX = 10,
	PM_QOS_DEVICE_THROUGHPUT = 11,
	PM_QOS_INTCAM_THROUGHPUT = 12,
	PM_QOS_DEVICE_THROUGHPUT_MAX = 13,
	PM_QOS_INTCAM_THROUGHPUT_MAX = 14,
	PM_QOS_BUS_THROUGHPUT = 15,
	PM_QOS_BUS_THROUGHPUT_MAX = 16,
	PM_QOS_NETWORK_THROUGHPUT = 17,
	PM_QOS_MEMORY_BANDWIDTH = 18,
	PM_QOS_DISPLAY_THROUGHPUT = 19,
	PM_QOS_DISPLAY_THROUGHPUT_MAX = 20,
	PM_QOS_CAM_THROUGHPUT = 21,
	PM_QOS_AUD_THROUGHPUT = 22,
	PM_QOS_IVA_THROUGHPUT = 23,
	PM_QOS_SCORE_THROUGHPUT = 24,
	PM_QOS_FSYS0_THROUGHPUT = 25,
	PM_QOS_CAM_THROUGHPUT_MAX = 26,
	PM_QOS_AUD_THROUGHPUT_MAX = 27,
	PM_QOS_IVA_THROUGHPUT_MAX = 28,
	PM_QOS_SCORE_THROUGHPUT_MAX = 29,
	PM_QOS_FSYS0_THROUGHPUT_MAX = 30,
	PM_QOS_MFC_THROUGHPUT = 31,
	PM_QOS_NPU_THROUGHPUT = 32,
	PM_QOS_MFC_THROUGHPUT_MAX = 33,
	PM_QOS_NPU_THROUGHPUT_MAX = 34,
	PM_QOS_GPU_THROUGHPUT_MIN = 35,
	PM_QOS_GPU_THROUGHPUT_MAX = 36,
};

static inline void pm_qos_add_request(struct pm_qos_request *req, int pm_qos_class, s32 value) {}
static inline void pm_qos_update_request(struct pm_qos_request *req, s32 new_value) {}
static inline void pm_qos_update_request_timeout(struct pm_qos_request *req, s32 new_value, unsigned long timeout_us) {}
static inline void pm_qos_remove_request(struct pm_qos_request *req) {}
static inline int pm_qos_request_active(struct pm_qos_request *req) { return 0; }
static inline int pm_qos_request(int pm_qos_class)
{
	switch (pm_qos_class) {
	case PM_QOS_CLUSTER0_FREQ_MAX:
	case PM_QOS_CLUSTER1_FREQ_MAX:
	case PM_QOS_CLUSTER2_FREQ_MAX:
	case PM_QOS_CPU_ONLINE_MAX:
	case PM_QOS_DEVICE_THROUGHPUT_MAX:
	case PM_QOS_INTCAM_THROUGHPUT_MAX:
	case PM_QOS_BUS_THROUGHPUT_MAX:
	case PM_QOS_DISPLAY_THROUGHPUT_MAX:
	case PM_QOS_CAM_THROUGHPUT_MAX:
	case PM_QOS_AUD_THROUGHPUT_MAX:
	case PM_QOS_IVA_THROUGHPUT_MAX:
	case PM_QOS_SCORE_THROUGHPUT_MAX:
	case PM_QOS_FSYS0_THROUGHPUT_MAX:
	case PM_QOS_MFC_THROUGHPUT_MAX:
	case PM_QOS_NPU_THROUGHPUT_MAX:
	case PM_QOS_GPU_THROUGHPUT_MAX:
		return INT_MAX;
	default:
		return 0;
	}
}

#define PM_QOS_CLUSTER0_FREQ_MAX_DEFAULT_VALUE INT_MAX
#define PM_QOS_CLUSTER1_FREQ_MAX_DEFAULT_VALUE INT_MAX
#define PM_QOS_CLUSTER2_FREQ_MAX_DEFAULT_VALUE INT_MAX
#define PM_QOS_BUS_THROUGHPUT_MAX_DEFAULT_VALUE INT_MAX
#define PM_QOS_DEVICE_THROUGHPUT_MAX_DEFAULT_VALUE INT_MAX
static inline void pm_qos_show_requests(int pm_qos_class) {}
static inline s32 pm_qos_read_req_value(int pm_qos_class, struct pm_qos_request *req) { return 0; }
static inline int pm_qos_add_notifier(int pm_qos_class, struct notifier_block *notifier) { return 0; }
static inline int pm_qos_remove_notifier(int pm_qos_class, struct notifier_block *notifier) { return 0; }

#endif

#endif
