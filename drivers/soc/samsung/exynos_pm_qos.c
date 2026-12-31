// SPDX-License-Identifier: GPL-2.0
/*
 * KMI-safe Exynos 9825 PM QoS implementation for Linux 5.10 GKI 2.0.
 * Uses the existing GKI struct pm_qos_request (plist_node + qos pointer)
 * without modifying any GKI kernel headers.
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/spinlock.h>
#include <linux/plist.h>
#include <linux/workqueue.h>
#include <linux/notifier.h>
#include <soc/samsung/exynos_pm_qos_compat.h>

#define EXYNOS_PM_QOS_NUM_CLASSES 38

struct exynos_pm_qos_object {
	struct pm_qos_constraints constraints;
	struct blocking_notifier_head notifiers;
	struct work_struct notify_work;
	spinlock_t lock;
	int class_id;
	bool initialized;
};

static struct exynos_pm_qos_object exynos_qos_objs[EXYNOS_PM_QOS_NUM_CLASSES];
static DEFINE_SPINLOCK(exynos_qos_init_lock);

static bool is_max_cap_class(int pm_qos_class)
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
		return true;
	default:
		return false;
	}
}

static void exynos_pm_qos_notify_work(struct work_struct *work)
{
	struct exynos_pm_qos_object *obj =
		container_of(work, struct exynos_pm_qos_object, notify_work);
	int class_id = obj->class_id;
	s32 val = READ_ONCE(obj->constraints.target_value);

	blocking_notifier_call_chain(&obj->notifiers, (unsigned long)val, &class_id);
}

static struct exynos_pm_qos_object *get_qos_obj(int pm_qos_class)
{
	struct exynos_pm_qos_object *obj;
	unsigned long flags;

	if (pm_qos_class <= 0 || pm_qos_class >= EXYNOS_PM_QOS_NUM_CLASSES)
		return NULL;

	obj = &exynos_qos_objs[pm_qos_class];
	if (likely(READ_ONCE(obj->initialized)))
		return obj;

	spin_lock_irqsave(&exynos_qos_init_lock, flags);
	if (!obj->initialized) {
		bool is_max = is_max_cap_class(pm_qos_class);

		plist_head_init(&obj->constraints.list);
		obj->constraints.default_value = is_max ? INT_MAX : 0;
		obj->constraints.no_constraint_value = is_max ? INT_MAX : 0;
		obj->constraints.target_value = is_max ? INT_MAX : 0;
		obj->constraints.type = is_max ? PM_QOS_MIN : PM_QOS_MAX;
		BLOCKING_INIT_NOTIFIER_HEAD(&obj->notifiers);
		obj->constraints.notifiers = &obj->notifiers;
		INIT_WORK(&obj->notify_work, exynos_pm_qos_notify_work);
		spin_lock_init(&obj->lock);
		obj->class_id = pm_qos_class;
		smp_wmb();
		WRITE_ONCE(obj->initialized, true);
	}
	spin_unlock_irqrestore(&exynos_qos_init_lock, flags);
	return obj;
}

static s32 recompute_target_locked(struct pm_qos_constraints *c)
{
	if (plist_head_empty(&c->list))
		return c->default_value;
	if (c->type == PM_QOS_MIN)
		return plist_first(&c->list)->prio;
	return plist_last(&c->list)->prio;
}

static void apply_request_update(struct exynos_pm_qos_object *obj,
				 struct pm_qos_request *req,
				 int action, s32 value)
{
	struct pm_qos_constraints *c = &obj->constraints;
	s32 prev_val, curr_val;
	unsigned long flags;

	if (value == PM_QOS_DEFAULT_VALUE)
		value = c->default_value;

	spin_lock_irqsave(&obj->lock, flags);
	prev_val = c->target_value;

	switch (action) {
	case 0: /* ADD */
		plist_node_init(&req->node, value);
		plist_add(&req->node, &c->list);
		break;
	case 1: /* UPDATE */
		if (req->node.prio != value) {
			plist_del(&req->node, &c->list);
			plist_node_init(&req->node, value);
			plist_add(&req->node, &c->list);
		}
		break;
	case 2: /* REMOVE */
		plist_del(&req->node, &c->list);
		break;
	}

	curr_val = recompute_target_locked(c);
	WRITE_ONCE(c->target_value, curr_val);
	spin_unlock_irqrestore(&obj->lock, flags);

	if (prev_val != curr_val && system_wq)
		schedule_work(&obj->notify_work);
}

int pm_qos_request_active(struct pm_qos_request *req)
{
	return req && req->qos != NULL;
}
EXPORT_SYMBOL_GPL(pm_qos_request_active);

int pm_qos_request(int pm_qos_class)
{
	struct exynos_pm_qos_object *obj = get_qos_obj(pm_qos_class);

	if (!obj)
		return is_max_cap_class(pm_qos_class) ? INT_MAX : 0;

	return READ_ONCE(obj->constraints.target_value);
}
EXPORT_SYMBOL_GPL(pm_qos_request);

s32 pm_qos_read_req_value(int pm_qos_class, struct pm_qos_request *req)
{
	if (!req || !req->qos)
		return is_max_cap_class(pm_qos_class) ? INT_MAX : 0;
	return req->node.prio;
}
EXPORT_SYMBOL_GPL(pm_qos_read_req_value);

void pm_qos_add_request(struct pm_qos_request *req, int pm_qos_class, s32 value)
{
	struct exynos_pm_qos_object *obj;

	if (!req)
		return;
	obj = get_qos_obj(pm_qos_class);
	if (!obj)
		return;
	if (req->qos) {
		pm_qos_update_request(req, value);
		return;
	}
	req->qos = &obj->constraints;
	apply_request_update(obj, req, 0, value);
}
EXPORT_SYMBOL_GPL(pm_qos_add_request);

void pm_qos_update_request(struct pm_qos_request *req, s32 new_value)
{
	struct exynos_pm_qos_object *obj;

	if (!req || !req->qos)
		return;
	obj = container_of(req->qos, struct exynos_pm_qos_object, constraints);
	apply_request_update(obj, req, 1, new_value);
}
EXPORT_SYMBOL_GPL(pm_qos_update_request);

void pm_qos_update_request_timeout(struct pm_qos_request *req, s32 new_value,
				   unsigned long timeout_us)
{
	/* Apply requested floor immediately (timeout decay optional) */
	pm_qos_update_request(req, new_value);
}
EXPORT_SYMBOL_GPL(pm_qos_update_request_timeout);

void pm_qos_remove_request(struct pm_qos_request *req)
{
	struct exynos_pm_qos_object *obj;

	if (!req || !req->qos)
		return;
	obj = container_of(req->qos, struct exynos_pm_qos_object, constraints);
	apply_request_update(obj, req, 2, 0);
	req->qos = NULL;
}
EXPORT_SYMBOL_GPL(pm_qos_remove_request);

int pm_qos_add_notifier(int pm_qos_class, struct notifier_block *notifier)
{
	struct exynos_pm_qos_object *obj = get_qos_obj(pm_qos_class);

	if (!obj || !notifier)
		return -EINVAL;
	return blocking_notifier_chain_register(&obj->notifiers, notifier);
}
EXPORT_SYMBOL_GPL(pm_qos_add_notifier);

int pm_qos_remove_notifier(int pm_qos_class, struct notifier_block *notifier)
{
	struct exynos_pm_qos_object *obj = get_qos_obj(pm_qos_class);

	if (!obj || !notifier)
		return -EINVAL;
	return blocking_notifier_chain_unregister(&obj->notifiers, notifier);
}
EXPORT_SYMBOL_GPL(pm_qos_remove_notifier);
