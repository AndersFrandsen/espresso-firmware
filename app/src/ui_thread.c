#include "lv_api_map.h"
#include <lvgl.h>
#include <lvgl_input_device.h>
#include <zephyr/kernel.h>
// #include "app_messages.h"
#include "lvgl/lv_ui.h"
#include <zephyr/drivers/display.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(ui_thread, LOG_LEVEL_INF);

void ui_thread_entry(void *p1, void *p2, void *p3)
{
	const struct device *display_dev = (const struct device *)p1;
	LOG_INF("UI Thread started with display device: %s", display_dev->name);

	/* Initialize LVGL */
	lv_ui_init();
	lv_task_handler();
	k_msleep(100);
	display_blanking_off(display_dev);

	while (1) {
		lv_task_handler();
		k_msleep(10);
	}
}
