#include "lv_ui.h"
#include "lv_ui_completed.h"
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
#include "widgets/lv_label.h"
#include "zephyr/logging/log.h"
#include "zephyr/toolchain.h"
#include <lvgl.h>

LOG_MODULE_REGISTER(ui, LOG_LEVEL_INF);

// Global external variables
lv_obj_t *label_weight;
lv_obj_t *label_time;
lv_style_t color_red;
lv_color_t color_black;
lv_style_t font_large;
lv_style_t font_medium;

// Global external enums
enum ground_dose chosen_dose = FOURTEEN;
enum brew_ratio chosen_ratio = ONE_TO_TWO;

static lv_obj_t *screen;
static lv_obj_t *view_home;
static lv_obj_t *view_adjust;
static lv_obj_t *view_place_cup;
static lv_obj_t *view_extract;
static lv_obj_t *view_completed;

void lv_event_home_brew_cb(lv_event_t *e);
void lv_event_adjustment_go_cb(lv_event_t *e);
void lv_event_extraction_abort_cb(lv_event_t *e);
static void ui_update_task();

static double last_weight;
static uint32_t last_time_ms;

/**
 * @brief Create a transparent container for a view
 */
void lv_ui_view_create(lv_obj_t *parent, lv_obj_t **view)
{
	*view = lv_obj_create(parent);
	lv_obj_set_size(*view, 320, 240);
	lv_obj_set_style_border_width(*view, 0, LV_PART_MAIN);
	lv_obj_set_style_bg_opa(*view, LV_OPA_TRANSP, LV_PART_MAIN);
	lv_obj_add_flag(*view, LV_OBJ_FLAG_HIDDEN);
}

/**
 * @brief Create a standard title label for a view
 */
lv_obj_t *create_title_label(lv_obj_t *parent, const char *text)
{
	lv_obj_t *label = lv_label_create(parent);
	lv_label_set_text(label, text);
	lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 10);
	// lv_obj_set_style_text_color(label, color_white, 0);
	lv_obj_add_style(label, &font_large, LV_PART_MAIN);
	return label;
}

/**
 * @brief Initialize LVGL UI
 */
void lv_ui_init(void)
{
	lv_style_init(&color_red);
	lv_style_set_bg_color(&color_red, lv_palette_main(LV_PALETTE_RED));
	lv_style_set_bg_grad_color(&color_red,
				   lv_palette_lighten(LV_PALETTE_RED, 3));

	color_black = lv_color_black();

	lv_style_init(&font_medium);
	lv_style_set_text_font(&font_medium, &lv_font_montserrat_18);
	lv_style_init(&font_large);
	lv_style_set_text_font(&font_large, &lv_font_montserrat_22);

	screen = lv_obj_create(NULL);

	lv_ui_home_init(screen, &view_home);
	lv_ui_adjustment_init(screen, &view_adjust);
	lv_ui_place_cup_init(screen, &view_place_cup);
	lv_ui_extraction_init(screen, &view_extract);
	lv_ui_completed_init(screen, &view_completed);

	lv_obj_clear_flag(view_home, LV_OBJ_FLAG_HIDDEN);
	lv_scr_load(screen);

	lv_timer_create(ui_update_task, 100, NULL);
}

/**
 * @brief UI update task
 *
 * Updates status on Extraction view and handles screen transitions.
 */
static void ui_update_task()
{
	app_message_t msg;
	if (k_msgq_get(&ui_queue, &msg, K_NO_WAIT) != 0) {
		return;
	}

	switch (msg.type) {
	case UI_STATUS_UPDATE: {
		last_weight = msg.payload.status.weight;
		last_time_ms = msg.payload.status.time_ms;

		int integer_weight = (int)last_weight;
		lv_label_set_text_fmt(label_weight, "%d g", integer_weight);

		int seconds = last_time_ms / 1000;
		lv_label_set_text_fmt(label_time, "%02u sec", seconds);
		break;
	}
	case UI_SHOW_EXTRACTION:
		lv_obj_add_flag(view_place_cup, LV_OBJ_FLAG_HIDDEN);
		lv_obj_clear_flag(view_extract, LV_OBJ_FLAG_HIDDEN);
		break;

	case UI_SHOW_COMPLETED:
		lv_ui_completed_set_results(last_weight, last_time_ms);
		lv_obj_add_flag(view_extract, LV_OBJ_FLAG_HIDDEN);
		lv_obj_clear_flag(view_completed, LV_OBJ_FLAG_HIDDEN);
		break;

	case UI_SHOW_HOME:
		lv_obj_add_flag(view_completed, LV_OBJ_FLAG_HIDDEN);
		lv_obj_add_flag(view_extract, LV_OBJ_FLAG_HIDDEN);
		lv_obj_add_flag(view_adjust, LV_OBJ_FLAG_HIDDEN);
		lv_obj_add_flag(view_place_cup, LV_OBJ_FLAG_HIDDEN);
		lv_obj_clear_flag(view_home, LV_OBJ_FLAG_HIDDEN);
		break;

	default:
		break;
	}
}

void lv_event_home_brew_cb(lv_event_t *e)
{
	ARG_UNUSED(e);
	lv_obj_add_flag(view_home, LV_OBJ_FLAG_HIDDEN);
	lv_obj_clear_flag(view_adjust, LV_OBJ_FLAG_HIDDEN);
}

void lv_event_adjustment_go_cb(lv_event_t *e)
{
	ARG_UNUSED(e);

	app_message_t msg;
	msg.type = CMD_START_BREW;
	msg.payload.target_weight = (double)chosen_dose * (double)chosen_ratio;

	if (k_msgq_put(&brew_queue, &msg, K_NO_WAIT) != 0) {
		LOG_ERR("Failed to send START command to brew_queue");
	}

	lv_obj_add_flag(view_adjust, LV_OBJ_FLAG_HIDDEN);
	lv_obj_clear_flag(view_place_cup, LV_OBJ_FLAG_HIDDEN);
}

void lv_event_extraction_abort_cb(lv_event_t *e)
{
	ARG_UNUSED(e);

	app_message_t msg;
	msg.type = CMD_STOP_BREW;
	if (k_msgq_put(&brew_queue, &msg, K_NO_WAIT) != 0) {
		LOG_ERR("Failed to send STOP command to brew_queue");
	}

	lv_obj_add_flag(view_extract, LV_OBJ_FLAG_HIDDEN);
	lv_obj_clear_flag(view_home, LV_OBJ_FLAG_HIDDEN);
}
