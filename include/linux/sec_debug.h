#ifndef _SEC_DEBUG_H_
#define _SEC_DEBUG_H_

#include <linux/types.h>
#include <linux/kernel.h>

static inline int sec_debug_get_debug_level(void) { return 0; }
static inline int sec_debug_is_enabled(void) { return 0; }
static inline void sec_debug_tsp_log(char *fmt, ...) {}
static inline void sec_debug_tsp_raw_data(char *fmt, ...) {}
static inline void sec_debug_tsp_log_msg(char *msg, char *fmt, ...) {}
static inline void sec_debug_tsp_raw_data_msg(char *msg, char *fmt, ...) {}
static inline void sec_debug_wacom_log(char *fmt, ...) {}
static inline void sec_debug_reboot_handler(void) {}
static inline void sec_debug_emergency_reboot(const char *str) {}
static inline void sec_debug_summary_add_infomon(char *name, unsigned int size, phys_addr_t pa, int type) {}
static inline void sec_debug_check_crash_key(unsigned int code, int value) {}

#endif
