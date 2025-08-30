#include "lv_ui.h"
#include "core/lv_obj.h"
#include "core/lv_obj_pos.h"
#include "core/lv_obj_style.h"
#include "misc/lv_color.h"
#include "widgets/lv_label.h"
#include "zephyr/logging/log.h"
#include <lvgl.h>

LOG_MODULE_DECLARE(ui, LOG_LEVEL_INF);

/**
 * @brief Init Extraction screen
 */
void lv_ui_extraction_init(lv_obj_t *parent, lv_obj_t **view_extract)
{
	lv_ui_view_create(parent, view_extract);

	// Title section
	lv_obj_t *title = lv_label_create(*view_extract);
	lv_label_set_text(title, "Extracting Coffee");
	lv_obj_set_width(title, 280);
	lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_set_style_text_font(title, &poppins_bold_22, 0);
	lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 0);

	lv_obj_t *subtitle = lv_label_create(*view_extract);
	lv_label_set_text(subtitle, "Watch the magic happen");
	lv_obj_set_width(subtitle, 280);
	lv_obj_set_style_text_align(subtitle, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_set_style_text_font(subtitle, &poppins_regular_16, 0);
	lv_obj_set_style_text_color(subtitle, lv_color_hex(0x666666), 0);
	lv_obj_align_to(subtitle, title, LV_ALIGN_OUT_BOTTOM_MID, 0, 2);

	// Weight card (blue gradient)
	lv_obj_t *weight_card = lv_obj_create(*view_extract);
	lv_obj_set_size(weight_card, 125, 125);
	lv_obj_align_to(weight_card, subtitle, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 20);
	lv_obj_set_style_bg_color(weight_card, lv_color_hex(0x1e3a8a), 0);
	lv_obj_set_style_bg_grad_color(weight_card, lv_color_hex(0x3b82f6), 0);
	lv_obj_set_style_bg_grad_dir(weight_card, LV_GRAD_DIR_VER, 0);
	lv_obj_set_style_radius(weight_card, 16, 0);
	lv_obj_set_style_border_width(weight_card, 0, 0);
	lv_obj_set_style_pad_all(weight_card, 8, 0);

	lv_obj_t *weight_icon = lv_label_create(weight_card);
	lv_label_set_text(weight_icon, FA_SYMBOL_WEIGHT);
	lv_obj_set_style_text_color(weight_icon, lv_color_white(), 0);
	lv_obj_set_style_text_font(weight_icon, &fa_icons_20, 0);
	lv_obj_align(weight_icon, LV_ALIGN_TOP_MID, -30, 0);

	lv_obj_t *weight_header = lv_label_create(weight_card);
	lv_label_set_text(weight_header, "Weight");
	lv_obj_set_style_text_color(weight_header, lv_color_white(), 0);
	lv_obj_set_style_text_font(weight_header, &poppins_bold_16, 0);
	lv_obj_align_to(weight_header, weight_icon, LV_ALIGN_OUT_RIGHT_MID, 4,
			0);

	label_weight = lv_label_create(weight_card);
	lv_label_set_text(label_weight, "0");
	lv_obj_set_style_text_color(label_weight, lv_color_white(), 0);
	lv_obj_set_style_text_font(label_weight, &poppins_bold_28, 0);
	lv_obj_align(label_weight, LV_ALIGN_CENTER, 0, 4);

	lv_obj_t *weight_unit = lv_label_create(weight_card);
	lv_label_set_text(weight_unit, "grams");
	lv_obj_set_style_text_color(weight_unit, lv_color_hex(0xE0E0E0), 0);
	lv_obj_set_style_text_font(weight_unit, &poppins_regular_14, 0);
	lv_obj_align(weight_unit, LV_ALIGN_BOTTOM_MID, 0, 0);

	// Time card (red gradient)
	lv_obj_t *time_card = lv_obj_create(*view_extract);
	lv_obj_set_size(time_card, 125, 125);
	lv_obj_align_to(time_card, subtitle, LV_ALIGN_OUT_BOTTOM_RIGHT, 0, 20);
	lv_obj_set_style_bg_color(time_card, lv_color_hex(0xdc2626), 0);
	lv_obj_set_style_bg_grad_color(time_card, lv_color_hex(0xef4444), 0);
	lv_obj_set_style_bg_grad_dir(time_card, LV_GRAD_DIR_VER, 0);
	lv_obj_set_style_radius(time_card, 16, 0);
	lv_obj_set_style_border_width(time_card, 0, 0);
	lv_obj_set_style_pad_all(time_card, 8, 0);

	lv_obj_t *time_icon = lv_label_create(time_card);
	lv_label_set_text(time_icon, FA_SYMBOL_STOPWATCH);
	lv_obj_set_style_text_color(time_icon, lv_color_white(), 0);
	lv_obj_set_style_text_font(time_icon, &fa_icons_20, 0);
	lv_obj_align(time_icon, LV_ALIGN_TOP_MID, -22, 0);

	lv_obj_t *time_header = lv_label_create(time_card);
	lv_label_set_text(time_header, "Time");
	lv_obj_set_style_text_color(time_header, lv_color_white(), 0);
	lv_obj_set_style_text_font(time_header, &poppins_bold_16, 0);
	lv_obj_align_to(time_header, time_icon, LV_ALIGN_OUT_RIGHT_MID, 4, 0);

	label_time = lv_label_create(time_card);
	lv_label_set_text(label_time, "0");
	lv_obj_set_style_text_color(label_time, lv_color_white(), 0);
	lv_obj_set_style_text_font(label_time, &poppins_bold_28, 0);
	lv_obj_align(label_time, LV_ALIGN_CENTER, 0, 4);

	lv_obj_t *time_unit = lv_label_create(time_card);
	lv_label_set_text(time_unit, "seconds");
	lv_obj_set_style_text_color(time_unit, lv_color_hex(0xE0E0E0), 0);
	lv_obj_set_style_text_font(time_unit, &poppins_regular_14, 0);
	lv_obj_align(time_unit, LV_ALIGN_BOTTOM_MID, 0, 0);
}
