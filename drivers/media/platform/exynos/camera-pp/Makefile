camerapp-objs := camerapp-sfr-api-common.o
obj-$(CONFIG_VIDEO_EXYNOS_CAMERA_POSTPROCESS)	+= camerapp.o
obj-$(CONFIG_VIDEO_EXYNOS_CAMERA_POSTPROCESS_GDC)	+= gdc/
obj-$(CONFIG_VIDEO_EXYNOS_CAMERA_POSTPROCESS_STR)	+= str/

subdir-ccflags-y += -include $(srctree)/drivers/media/platform/exynos/fimc-is2/include/fimc-is-compat-510.h -Wno-vla-extension
