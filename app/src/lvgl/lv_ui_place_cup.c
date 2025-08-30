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

LV_IMG_DECLARE(coffee_bean_2);

static void anim_set_size(void *obj, int32_t size);

/**
 * @brief Init Cup Placement screen
 */
void lv_ui_place_cup_init(lv_obj_t *parent, lv_obj_t **view_place_cup)
{
	lv_ui_view_create(parent, view_place_cup);

	// Coffee gradient colors
	lv_color_t coffee_dark = lv_color_hex(0x8B4513);
	lv_color_t coffee_light = lv_color_hex(0xCD853F);

	// Circle with coffee gradient
	lv_obj_t *circle = lv_obj_create(*view_place_cup);
	lv_obj_set_size(circle, 80, 80);
	lv_obj_set_style_radius(circle, LV_RADIUS_CIRCLE, 0);
	lv_obj_set_style_bg_color(circle, coffee_dark, 0);
	lv_obj_set_style_bg_grad_color(circle, coffee_light, 0);
	lv_obj_set_style_bg_grad_dir(circle, LV_GRAD_DIR_VER, 0);
	lv_obj_set_style_border_width(circle, 0, 0);
	lv_obj_align(circle, LV_ALIGN_TOP_MID, 0, 0);

	// Cup icon - recolored to white
	lv_obj_t *cup_icon = lv_img_create(circle);
	lv_img_set_src(cup_icon, &coffee_bean_2);
	lv_obj_set_style_img_recolor(cup_icon, lv_color_white(), 0);
	lv_obj_set_style_img_recolor_opa(cup_icon, LV_OPA_COVER, 0);
	lv_obj_center(cup_icon);

	// Pulsing animation
	static lv_anim_t a;
	lv_anim_init(&a);
	lv_anim_set_var(&a, circle);
	lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)anim_set_size);
	lv_anim_set_values(&a, 70, 90);
	lv_anim_set_time(&a, 1000);
	lv_anim_set_playback_time(&a, 1000);
	lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
	lv_anim_start(&a);

	// "Place Your Cup" title
	lv_obj_t *label = lv_label_create(*view_place_cup);
	lv_label_set_text(label, "Place Your Cup");
	lv_obj_set_width(label, 300);
	lv_obj_align_to(label, circle, LV_ALIGN_OUT_BOTTOM_MID, 0, 12);
	lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_add_style(label, &font_large, LV_PART_MAIN);

	// Description text
	lv_obj_t *desc = lv_label_create(*view_place_cup);
	lv_label_set_text(desc,
			  "Place your cup on the scale\nto begin brewing");
	lv_obj_set_width(desc, 280);
	lv_obj_set_style_text_font(desc, &lv_font_montserrat_14, 0);
	lv_obj_set_style_text_align(desc, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_set_style_text_color(desc, lv_color_hex(0x666666), 0);
	lv_obj_align_to(desc, label, LV_ALIGN_OUT_BOTTOM_MID, 0, 8);
}

static void anim_set_size(void *obj, int32_t size)
{
	lv_obj_set_size(obj, size, size);
}
