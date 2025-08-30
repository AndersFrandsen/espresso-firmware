#include "lv_ui.h"
#include "core/lv_event.h"
#include "core/lv_obj.h"
#include "core/lv_obj_pos.h"
#include "core/lv_obj_style.h"
#include "misc/lv_area.h"
#include "misc/lv_color.h"
#include "misc/lv_style.h"
#include "widgets/lv_label.h"
#include "zephyr/logging/log.h"
#include <lvgl.h>

LOG_MODULE_DECLARE(ui, LOG_LEVEL_INF);

static void create_adjustment_control(lv_obj_t *parent,
				      const char *heading_text,
				      const char *value_text,
				      const char *unit_text,
				      lv_event_cb_t increment_cb,
				      lv_event_cb_t decrement_cb);
static void lv_ui_increment_dose_event_cb(lv_event_t *e);
static void lv_ui_decrement_dose_event_cb(lv_event_t *e);
static void lv_ui_increment_ratio_event_cb(lv_event_t *e);
static void lv_ui_decrement_ratio_event_cb(lv_event_t *e);

/**
 * @brief Init Adjustment screen
 */
void lv_ui_adjustment_init(lv_obj_t *parent, lv_obj_t **view_adjust)
{
	lv_ui_view_create(parent, view_adjust);

	lv_color_t coffee_dark = lv_color_hex(0x8B4513);
	lv_color_t coffee_light = lv_color_hex(0xCD853F);

	lv_obj_t *container = lv_obj_create(*view_adjust);
	lv_obj_set_size(container, 290, 150);
	lv_obj_align(container, LV_ALIGN_TOP_MID, 0, 0);
	lv_obj_set_style_bg_color(container, lv_color_hex(0xc2b37a), 0);
	lv_obj_set_style_radius(container, 16, 0);
	lv_obj_set_style_border_color(container, lv_color_hex(0xF5E6D3), 0);

	lv_obj_t *dose = lv_obj_create(container);
	lv_obj_set_size(dose, 260, 65);
	lv_obj_align(dose, LV_ALIGN_TOP_MID, 0, 0);
	lv_obj_set_style_bg_opa(dose, LV_OPA_TRANSP, 0);
	lv_obj_set_style_border_width(dose, 0, 0);

	create_adjustment_control(dose, "Dose", "14", "g",
				  lv_ui_increment_dose_event_cb,
				  lv_ui_decrement_dose_event_cb);

	lv_obj_t *ratio = lv_obj_create(container);
	lv_obj_set_size(ratio, 260, 65);
	lv_obj_align(ratio, LV_ALIGN_BOTTOM_MID, 0, 0);
	lv_obj_set_style_bg_opa(ratio, LV_OPA_TRANSP, 0);
	lv_obj_set_style_border_width(ratio, 0, 0);

	create_adjustment_control(ratio, "Ratio", "1:2", "",
				  lv_ui_increment_ratio_event_cb,
				  lv_ui_decrement_ratio_event_cb);

	lv_obj_t *button = lv_btn_create(*view_adjust);
	lv_obj_align(button, LV_ALIGN_BOTTOM_MID, 0, 0);
	lv_obj_set_size(button, 200, 45);
	lv_obj_set_style_bg_color(button, coffee_dark, 0);
	lv_obj_set_style_bg_grad_color(button, coffee_light, 0);
	lv_obj_set_style_bg_grad_dir(button, LV_GRAD_DIR_HOR, 0);
	lv_obj_set_style_radius(button, 12, 0);

	lv_obj_add_event_cb(button, lv_event_adjustment_go_cb, LV_EVENT_CLICKED,
			    NULL);

	lv_obj_t *label_button = lv_label_create(button);
	lv_label_set_text(label_button, LV_SYMBOL_OK " Ready to Brew");
	lv_obj_center(label_button);
}

/**
 * @brief Create an adjustment control
 */
static void create_adjustment_control(lv_obj_t *parent,
				      const char *heading_text,
				      const char *value_text,
				      const char *unit_text,
				      lv_event_cb_t increment_cb,
				      lv_event_cb_t decrement_cb)
{
	// Gray colors for buttons
	lv_color_t gray_bg = lv_color_hex(0xE5E7EB);
	lv_color_t gray_text = lv_color_hex(0x4B5563);

	// Heading
	lv_obj_t *heading = lv_label_create(parent);
	lv_obj_set_style_text_font(heading, &poppins_regular_16, 0);
	lv_label_set_text(heading, heading_text);
	lv_obj_align(heading, LV_ALIGN_LEFT_MID, 0, 0);

	// Unit Label
	lv_obj_t *unit_label = lv_label_create(parent);
	lv_obj_set_style_text_font(unit_label, &poppins_bold_16, 0);
	lv_obj_set_style_text_color(unit_label, color_black, 0);
	lv_label_set_text(unit_label, unit_text);
	lv_obj_align(unit_label, LV_ALIGN_CENTER, 55, 0);

	// Value Label
	lv_obj_t *value_label = lv_label_create(parent);
	lv_obj_set_style_text_font(value_label, &poppins_bold_16, 0);
	lv_obj_set_style_text_color(value_label, color_black, 0);
	lv_label_set_text(value_label, value_text);
	lv_obj_align_to(value_label, unit_label, LV_ALIGN_OUT_LEFT_MID, 0, 0);

	// Increment Button (+)
	lv_obj_t *btn_increment = lv_btn_create(parent);
	lv_obj_set_size(btn_increment, 40, 40);
	lv_obj_align(btn_increment, LV_ALIGN_RIGHT_MID, 0, 0);
	lv_obj_set_style_radius(btn_increment, LV_RADIUS_CIRCLE, 0);
	lv_obj_set_style_bg_color(btn_increment, gray_bg, 0);
	lv_obj_set_style_bg_img_src(btn_increment, LV_SYMBOL_PLUS, 0);
	lv_obj_set_style_text_color(btn_increment, gray_text, 0);
	lv_obj_add_event_cb(btn_increment, increment_cb, LV_EVENT_ALL,
			    value_label);

	// Decrement Button (-)
	lv_obj_t *btn_decrement = lv_btn_create(parent);
	lv_obj_set_size(btn_decrement, 40, 40);
	lv_obj_align(btn_decrement, LV_ALIGN_CENTER, -10, 0);
	lv_obj_set_style_radius(btn_decrement, LV_RADIUS_CIRCLE, 0);
	lv_obj_set_style_bg_color(btn_decrement, gray_bg, 0);
	lv_obj_set_style_bg_img_src(btn_decrement, LV_SYMBOL_MINUS, 0);
	lv_obj_set_style_text_color(btn_decrement, gray_text, 0);
	lv_obj_add_event_cb(btn_decrement, decrement_cb, LV_EVENT_ALL,
			    value_label);
}

static void lv_ui_increment_dose_event_cb(lv_event_t *e)
{
	lv_obj_t *label = lv_event_get_user_data(e);
	lv_event_code_t code = lv_event_get_code(e);
	if (code == LV_EVENT_SHORT_CLICKED ||
	    code == LV_EVENT_LONG_PRESSED_REPEAT) {
		if (chosen_dose < TWENTY) {
			chosen_dose++;
			lv_label_set_text_fmt(label, "%d", chosen_dose);
		}
	}
}

static void lv_ui_decrement_dose_event_cb(lv_event_t *e)
{
	lv_obj_t *label = lv_event_get_user_data(e);
	lv_event_code_t code = lv_event_get_code(e);
	if (code == LV_EVENT_SHORT_CLICKED ||
	    code == LV_EVENT_LONG_PRESSED_REPEAT) {
		if (chosen_dose > TEN) {
			chosen_dose--;
			lv_label_set_text_fmt(label, "%d", chosen_dose);
		}
	}
}

static void lv_ui_increment_ratio_event_cb(lv_event_t *e)
{
	lv_obj_t *label = lv_event_get_user_data(e);
	lv_event_code_t code = lv_event_get_code(e);
	if (code == LV_EVENT_SHORT_CLICKED ||
	    code == LV_EVENT_LONG_PRESSED_REPEAT) {
		if (chosen_ratio < ONE_TO_THREE) {
			chosen_ratio++;
			lv_label_set_text_fmt(label, "1:%d", chosen_ratio);
		}
	}
}

static void lv_ui_decrement_ratio_event_cb(lv_event_t *e)
{
	lv_obj_t *label = lv_event_get_user_data(e);
	lv_event_code_t code = lv_event_get_code(e);
	if (code == LV_EVENT_SHORT_CLICKED ||
	    code == LV_EVENT_LONG_PRESSED_REPEAT) {
		if (chosen_ratio > ONE_TO_ONE) {
			chosen_ratio--;
			lv_label_set_text_fmt(label, "1:%d", chosen_ratio);
		}
	}
}
