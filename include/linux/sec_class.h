#ifndef _SEC_CLASS_H_
#define _SEC_CLASS_H_

#include <linux/device.h>

extern struct class *sec_class;
extern struct device *sec_device_create(void *drvdata, const char *fmt);
extern void sec_device_destroy(dev_t devt);

#endif
