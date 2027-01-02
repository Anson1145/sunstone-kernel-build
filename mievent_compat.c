// SPDX-License-Identifier: GPL-2.0-only
/*
 * mievent_compat.c
 *
 * sunstone 的闭源 MIEV (MiSight) 实现未开源，但 4 个 vendor 模块
 * (machine_dlkm / mbhc_dlkm / sipa_dlkm / bt_fm_slim) 引用了
 * cdev_tevent_* 五个符号，原厂内核导出了它们。
 *
 * 注意：不能 include <miev/mievent.h>——CONFIG_MIEV 在 Kconfig 里
 * 没有定义项，头文件会走 #else 分支提供 static inline 空实现，
 * 与本文件的外部定义冲突。这里按头文件里的声明原样重写。
 */

#include <linux/kernel.h>
#include <linux/export.h>
#include <linux/module.h>

struct misight_mievent {
	unsigned int eventid;
	unsigned int para_cnt;
	unsigned int used_size;
	long long time;
	char **buf_ptr;
};

struct misight_mievent *cdev_tevent_alloc(unsigned int eventid)
{
	return NULL;
}
EXPORT_SYMBOL_GPL(cdev_tevent_alloc);

int cdev_tevent_add_int(struct misight_mievent *event, const char *key,
			long value)
{
	return 0;
}
EXPORT_SYMBOL_GPL(cdev_tevent_add_int);

int cdev_tevent_add_str(struct misight_mievent *event, const char *key,
			const char *value)
{
	return 0;
}
EXPORT_SYMBOL_GPL(cdev_tevent_add_str);

int cdev_tevent_write(struct misight_mievent *event)
{
	return 0;
}
EXPORT_SYMBOL_GPL(cdev_tevent_write);

void cdev_tevent_destroy(struct misight_mievent *event)
{
}
EXPORT_SYMBOL_GPL(cdev_tevent_destroy);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("sunstone MIEV compat stubs for vendor audio modules");
