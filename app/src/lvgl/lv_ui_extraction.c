#include "lv_ui.h"
#include "font/lv_font.h"
#include "../app_messages.h"
#include "core/lv_disp.h"
#include "core/lv_event.h"
#include "core/lv_obj.h"
#include "core/lv_obj_pos.h"
#include "core/lv_obj_style.h"
#include "misc/lv_area.h"
#include "misc/lv_color.h"
#include "misc/lv_style.h"
#include "widgets/lv_img.h"
#include "widgets/lv_label.h"
#include "zephyr/logging/log.h"
#include "zephyr/random/random.h"
#include "zephyr/toolchain.h"
#include <lvgl.h>

LOG_MODULE_DECLARE(ui, LOG_LEVEL_INF);

static void lv_ui_arc_set_angle(void *obj, int32_t v);

/**
 * @brief Init Extraction screen
 */
void lv_ui_extraction_init(lv_obj_t *parent, lv_obj_t **view_extract)
{
	lv_ui_view_create(parent, view_extract);

	// TODO: fix
	// create_title_label(*view_extract, "Extracting");

	lv_obj_t *arc = lv_arc_create(*view_extract);
	lv_obj_set_size(arc, 100, 100);
	lv_arc_set_rotation(arc, 270);
	lv_arc_set_bg_angles(arc, 0, 360);
	lv_obj_remove_style(arc, NULL, LV_PART_KNOB);
	lv_obj_clear_flag(arc, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_center(arc);

	lv_anim_t a;
	lv_anim_init(&a);
	lv_anim_set_var(&a, arc);
	lv_anim_set_exec_cb(&a, lv_ui_arc_set_angle);
	lv_anim_set_time(&a, 1000);
	lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
	lv_anim_set_repeat_delay(&a, 500);
	lv_anim_set_values(&a, 0, 100);
	lv_anim_start(&a);

	label_weight = lv_label_create(arc);
	lv_label_set_text(label_weight, "0");
	lv_obj_set_style_text_color(label_weight, color_black, 0);
	lv_obj_align(label_weight, LV_ALIGN_CENTER, 0, 0);
	lv_obj_add_style(label_weight, &font_medium, LV_PART_MAIN);

	label_time = lv_label_create(*view_extract);
	lv_label_set_text(label_time, "00:00");
	lv_obj_align(label_time, LV_ALIGN_CENTER, 0, 70);
	lv_obj_set_style_text_color(label_time, color_black, 0);
	lv_obj_add_style(label_time, &font_medium, LV_PART_MAIN);

	lv_obj_t *button = lv_btn_create(*view_extract);
	lv_obj_align(button, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
	lv_obj_set_size(button, 50, 50);
	lv_obj_set_style_radius(button, LV_RADIUS_CIRCLE, 0);
	lv_obj_add_style(button, &color_red, 0);
	lv_obj_set_style_bg_img_src(button, LV_SYMBOL_STOP, 0);

	lv_obj_add_event_cb(button, lv_event_extraction_abort_cb,
			    LV_EVENT_CLICKED, NULL);
}

static void lv_ui_arc_set_angle(void *obj, int32_t v)
{
	lv_arc_set_value(obj, v);
}
