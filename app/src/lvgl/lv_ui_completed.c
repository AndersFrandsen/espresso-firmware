#include "lv_ui.h"
#include "lv_ui_completed.h"
#include "font/lv_font.h"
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

static void anim_pulse_size(void *obj, int32_t size);

static lv_obj_t *label_final_weight;
static lv_obj_t *label_final_time;

/**
 * @brief Init Completed screen
 */
void lv_ui_completed_init(lv_obj_t *parent, lv_obj_t **view_completed)
{
	lv_ui_view_create(parent, view_completed);

	// Success circle with green gradient
	lv_obj_t *circle = lv_obj_create(*view_completed);
	lv_obj_set_size(circle, 80, 80);
	lv_obj_set_style_radius(circle, LV_RADIUS_CIRCLE, 0);
	lv_obj_set_style_bg_color(circle, lv_color_hex(0x22C55E), 0);
	lv_obj_set_style_bg_grad_color(circle, lv_color_hex(0x16A34A), 0);
	lv_obj_set_style_bg_grad_dir(circle, LV_GRAD_DIR_VER, 0);
	lv_obj_set_style_border_width(circle, 0, 0);
	lv_obj_align(circle, LV_ALIGN_TOP_MID, 0, 0);

	// Checkmark icon
	lv_obj_t *check = lv_label_create(circle);
	lv_label_set_text(check, LV_SYMBOL_OK);
	lv_obj_set_style_text_color(check, lv_color_white(), 0);
	lv_obj_add_style(check, &font_large, LV_PART_MAIN);
	lv_obj_center(check);

	// Pulsing animation
	static lv_anim_t a;
	lv_anim_init(&a);
	lv_anim_set_var(&a, circle);
	lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)anim_pulse_size);
	lv_anim_set_values(&a, 75, 85);
	lv_anim_set_time(&a, 1000);
	lv_anim_set_playback_time(&a, 1000);
	lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
	lv_anim_start(&a);

	// "Brew Completed!" title
	lv_obj_t *title = lv_label_create(*view_completed);
	lv_label_set_text(title, "Brew Completed!");
	lv_obj_set_width(title, 300);
	lv_obj_align_to(title, circle, LV_ALIGN_OUT_BOTTOM_MID, 0, 12);
	lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_add_style(title, &font_large, LV_PART_MAIN);

	// Subtitle
	lv_obj_t *subtitle = lv_label_create(*view_completed);
	lv_label_set_text(subtitle, "Your coffee is ready to enjoy");
	lv_obj_set_width(subtitle, 300);
	lv_obj_set_style_text_font(subtitle, &lv_font_montserrat_12, 0);
	lv_obj_set_style_text_align(subtitle, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_set_style_text_color(subtitle, lv_color_hex(0x666666), 0);
	lv_obj_align_to(subtitle, title, LV_ALIGN_OUT_BOTTOM_MID, 0, 4);

	// Results container
	lv_obj_t *results = lv_obj_create(*view_completed);
	lv_obj_set_size(results, 280, 70);
	lv_obj_align_to(results, subtitle, LV_ALIGN_OUT_BOTTOM_MID, 0, 12);
	lv_obj_set_style_bg_color(results, lv_color_white(), 0);
	lv_obj_set_style_border_color(results, lv_color_hex(0xE5E5E5), 0);
	lv_obj_set_style_border_width(results, 1, 0);
	lv_obj_set_style_radius(results, 16, 0);
	lv_obj_set_style_pad_all(results, 12, 0);
	lv_obj_set_flex_flow(results, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(results, LV_FLEX_ALIGN_SPACE_EVENLY,
			      LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	// Left column - Final Weight
	lv_obj_t *weight_col = lv_obj_create(results);
	lv_obj_set_size(weight_col, 120, LV_SIZE_CONTENT);
	lv_obj_set_style_bg_opa(weight_col, LV_OPA_TRANSP, 0);
	lv_obj_set_style_border_width(weight_col, 0, 0);
	lv_obj_set_style_pad_all(weight_col, 0, 0);
	lv_obj_set_flex_flow(weight_col, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(weight_col, LV_FLEX_ALIGN_CENTER,
			      LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	lv_obj_t *weight_header = lv_label_create(weight_col);
	lv_label_set_text(weight_header, "Final Weight");
	lv_obj_set_style_text_font(weight_header, &lv_font_montserrat_12, 0);
	lv_obj_set_style_text_color(weight_header, lv_color_hex(0x666666), 0);

	label_final_weight = lv_label_create(weight_col);
	lv_label_set_text(label_final_weight, "0g");
	lv_obj_add_style(label_final_weight, &font_large, LV_PART_MAIN);

	// Right column - Extraction Time
	lv_obj_t *time_col = lv_obj_create(results);
	lv_obj_set_size(time_col, 120, LV_SIZE_CONTENT);
	lv_obj_set_style_bg_opa(time_col, LV_OPA_TRANSP, 0);
	lv_obj_set_style_border_width(time_col, 0, 0);
	lv_obj_set_style_pad_all(time_col, 0, 0);
	lv_obj_set_flex_flow(time_col, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(time_col, LV_FLEX_ALIGN_CENTER,
			      LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	lv_obj_t *time_header = lv_label_create(time_col);
	lv_label_set_text(time_header, "Extraction Time");
	lv_obj_set_style_text_font(time_header, &lv_font_montserrat_12, 0);
	lv_obj_set_style_text_color(time_header, lv_color_hex(0x666666), 0);

	label_final_time = lv_label_create(time_col);
	lv_label_set_text(label_final_time, "0s");
	lv_obj_add_style(label_final_time, &font_large, LV_PART_MAIN);
}

/**
 * @brief Update the completed screen with final brew results
 */
void lv_ui_completed_set_results(double weight, uint32_t time_ms)
{
	int integer_weight = (int)weight;
	lv_label_set_text_fmt(label_final_weight, "%dg", integer_weight);

	int seconds = time_ms / 1000;
	lv_label_set_text_fmt(label_final_time, "%ds", seconds);
}

static void anim_pulse_size(void *obj, int32_t size)
{
	lv_obj_set_size(obj, size, size);
}
