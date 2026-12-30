#ifndef _EXYNOS_PM_QOS_COMPAT_H_
#define _EXYNOS_PM_QOS_COMPAT_H_

#include <linux/pm_qos.h>

#ifndef PM_QOS_DISPLAY_THROUGHPUT
enum exynos_pm_qos_class {
	PM_QOS_CPU_DMA_LATENCY_COMPAT = 100,
	PM_QOS_DEVICE_THROUGHPUT,
	PM_QOS_INTCAM_THROUGHPUT,
	PM_QOS_BUS_THROUGHPUT,
	PM_QOS_BUS_THROUGHPUT_MAX,
	PM_QOS_DISPLAY_THROUGHPUT,
	PM_QOS_DISPLAY_THROUGHPUT_MAX,
	PM_QOS_CAM_THROUGHPUT,
	PM_QOS_AUD_THROUGHPUT,
	PM_QOS_MFC_THROUGHPUT,
	PM_QOS_NPU_THROUGHPUT,
	PM_QOS_CLUSTER0_FREQ_MIN,
	PM_QOS_CLUSTER0_FREQ_MAX,
	PM_QOS_CLUSTER1_FREQ_MIN,
	PM_QOS_CLUSTER1_FREQ_MAX,
	PM_QOS_CLUSTER2_FREQ_MIN,
	PM_QOS_CLUSTER2_FREQ_MAX,
	PM_QOS_CPU_ONLINE_MIN,
	PM_QOS_CPU_ONLINE_MAX,
	PM_QOS_GPU_THROUGHPUT_MIN,
	PM_QOS_GPU_THROUGHPUT_MAX,
};

static inline void pm_qos_add_request(struct pm_qos_request *req, int pm_qos_class, s32 value) {}
static inline void pm_qos_update_request(struct pm_qos_request *req, s32 new_value) {}
static inline void pm_qos_update_request_timeout(struct pm_qos_request *req, s32 new_value, unsigned long timeout_us) {}
static inline void pm_qos_remove_request(struct pm_qos_request *req) {}
static inline int pm_qos_request_active(struct pm_qos_request *req) { return 0; }
static inline int pm_qos_request(int pm_qos_class) { return 0; }

#define PM_QOS_CLUSTER0_FREQ_MAX_DEFAULT_VALUE INT_MAX
#define PM_QOS_CLUSTER1_FREQ_MAX_DEFAULT_VALUE INT_MAX
#define PM_QOS_CLUSTER2_FREQ_MAX_DEFAULT_VALUE INT_MAX
static inline void pm_qos_show_requests(int pm_qos_class) {}


#include <linux/notifier.h>
static inline s32 pm_qos_read_req_value(int pm_qos_class, struct pm_qos_request *req) { return 0; }
static inline int pm_qos_add_notifier(int pm_qos_class, struct notifier_block *notifier) { return 0; }
static inline int pm_qos_remove_notifier(int pm_qos_class, struct notifier_block *notifier) { return 0; }

#endif

#endif
