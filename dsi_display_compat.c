// SPDX-License-Identifier: GPL-2.0-only
/*
 * dsi_display_compat.c
 *
 * sunstone 内核树的 drivers/gpu/drm/drm_sysfs.c 使用 CONFIG_BUILD_QGKI
 * 引用了旧版小米 display 栈的 8 个 dsi_display_* 函数；但 sunstone 的
 * techpack/display 未开源（stub），从同平台 redwood-s-oss 借来的
 * techpack 是新一代 mi_disp 架构，不含这些函数。
 *
 * 本文件为 redwood techpack 补上这些符号：
 *  - 8 个 dsi_display_* -> 只读状态 / 返回 -EOPNOTSUPP，不写硬件；
 *  - drm_register_client / drm_unregister_client
 *      -> 把 mi_disp_notifier 的 DPMS 事件桥接成旧 drm_notifier 回调格式；
 *  - mi_display_pm_suspend_callback_set -> 空实现。
 */

#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/notifier.h>
#include <linux/export.h>
#include <linux/module.h>

#include <drm/drm_connector.h>
#include <drm/drm_notifier.h>
#include <drm/mi_disp_notifier.h>

static BLOCKING_NOTIFIER_HEAD(drm_notifier_list);

/* 把 mi_disp_notifier 的 DPMS 事件转发给旧 drm_notifier 客户端 */
static int dsi_compat_notifier_cb(struct notifier_block *nb,
				  unsigned long val, void *data)
{
	struct mi_disp_notifier *mdata = data;
	struct drm_notify_data evdata;
	int blank;

	if (!mdata || !mdata->data)
		return NOTIFY_DONE;

	blank = *(int *)mdata->data;
	evdata.is_primary = (mdata->disp_id == MI_DISPLAY_PRIMARY);
	evdata.data = &blank;

	switch (val) {
	case MI_DISP_DPMS_EARLY_EVENT:
		blocking_notifier_call_chain(&drm_notifier_list,
					     DRM_EARLY_EVENT_BLANK, &evdata);
		break;
	case MI_DISP_DPMS_EVENT:
		blocking_notifier_call_chain(&drm_notifier_list,
					     DRM_EVENT_BLANK, &evdata);
		break;
	default:
		break;
	}

	return NOTIFY_OK;
}

static struct notifier_block dsi_compat_nb = {
	.notifier_call = dsi_compat_notifier_cb,
};

int drm_register_client(struct notifier_block *nb)
{
	return blocking_notifier_chain_register(&drm_notifier_list, nb);
}
EXPORT_SYMBOL(drm_register_client);

int drm_unregister_client(struct notifier_block *nb)
{
	return blocking_notifier_chain_unregister(&drm_notifier_list, nb);
}
EXPORT_SYMBOL(drm_unregister_client);

int drm_notifier_call_chain(unsigned long val, void *v)
{
	return blocking_notifier_call_chain(&drm_notifier_list, val, v);
}
EXPORT_SYMBOL(drm_notifier_call_chain);

ssize_t dsi_display_mipi_reg_read(struct drm_connector *connector, char *buf)
{
	return -EOPNOTSUPP;
}
EXPORT_SYMBOL(dsi_display_mipi_reg_read);

ssize_t dsi_display_mipi_reg_write(struct drm_connector *connector,
				   char *buf, size_t count)
{
	return -EOPNOTSUPP;
}
EXPORT_SYMBOL(dsi_display_mipi_reg_write);

ssize_t dsi_display_set_hbm(struct drm_connector *connector, int hbm_status)
{
	return -EOPNOTSUPP;
}
EXPORT_SYMBOL(dsi_display_set_hbm);

ssize_t dsi_display_get_hbm_status(struct drm_connector *connector)
{
	return 0;
}
EXPORT_SYMBOL(dsi_display_get_hbm_status);

ssize_t dsi_display_set_doze_brightness(struct drm_connector *connector,
					int doze_brightness)
{
	return -EOPNOTSUPP;
}
EXPORT_SYMBOL(dsi_display_set_doze_brightness);

ssize_t dsi_display_get_doze_brightness(struct drm_connector *connector)
{
	return 0;
}
EXPORT_SYMBOL(dsi_display_get_doze_brightness);

ssize_t dsi_display_set_flat_mode(struct drm_connector *connector, int flat_mode)
{
	return -EOPNOTSUPP;
}
EXPORT_SYMBOL(dsi_display_set_flat_mode);

ssize_t dsi_display_get_flat_mode(struct drm_connector *connector)
{
	return 0;
}
EXPORT_SYMBOL(dsi_display_get_flat_mode);

typedef int (*mi_display_pm_suspend_callback)(void);

void mi_display_pm_suspend_callback_set(mi_display_pm_suspend_callback cb)
{
}
EXPORT_SYMBOL(mi_display_pm_suspend_callback_set);

static int __init dsi_compat_init(void)
{
	mi_disp_register_client(&dsi_compat_nb);
	return 0;
}
late_initcall(dsi_compat_init);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("sunstone DSI display compat bridge for redwood techpack");
