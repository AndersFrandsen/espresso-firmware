#include "lv_ui.h"
#include "core/lv_event.h"
#include "core/lv_obj.h"
#include "core/lv_obj_pos.h"
#include "core/lv_obj_style.h"
#include "misc/lv_area.h"
#include "misc/lv_color.h"
#include "widgets/lv_img.h"
#include "widgets/lv_label.h"
#include "zephyr/logging/log.h"
#include "zephyr/random/random.h"
#include <lvgl.h>

LOG_MODULE_DECLARE(ui, LOG_LEVEL_INF);

LV_IMG_DECLARE(coffee_bean_2);

const char *bad_jokes[] = {
	"\"How did the hipster burn his tongue?\nHe drank his coffee before it "
	"was cool.\"",
	"\"What's a barista's favorite exercise?\nThe French press!\"",
	"\"Why do coffee beans never get a break?\nBecause they're always "
	"getting roasted!\"",
	"\"Espresso may not solve all problems.\nBut it's worth a shot!\"",
	"\"I told my coffee it needs to chill.\nNow it's iced coffee.\"",
	"\"How do coffee beans say goodbye?\nSee you latte!\"",
	"\"Why did the coffee file a police report?\nIt got mugged!\""};

/**
 * @brief Init Home screen
 */
void lv_ui_home_init(lv_obj_t *parent, lv_obj_t **view_home)
{
	lv_ui_view_create(parent, view_home);

	lv_color_t coffee_dark = lv_color_hex(0x8B4513);
	lv_color_t coffee_light = lv_color_hex(0xCD853F);

	// Coffee bean circle
	lv_obj_t *circle = lv_obj_create(*view_home);
	lv_obj_set_size(circle, 80, 80);
	lv_obj_set_style_radius(circle, LV_RADIUS_CIRCLE, 0);
	lv_obj_set_style_bg_color(circle, coffee_dark, 0);
	lv_obj_set_style_bg_grad_color(circle, coffee_light, 0);
	lv_obj_set_style_bg_grad_dir(circle, LV_GRAD_DIR_VER, 0);
	lv_obj_set_style_border_width(circle, 0, 0);
	lv_obj_align(circle, LV_ALIGN_TOP_MID, 0, 0);

	// Coffee bean icon
	lv_obj_t *coffee_bean_icon = lv_img_create(circle);
	lv_img_set_src(coffee_bean_icon, &coffee_bean_2);
	lv_obj_set_style_img_recolor(coffee_bean_icon, lv_color_white(), 0);
	lv_obj_set_style_img_recolor_opa(coffee_bean_icon, LV_OPA_COVER, 0);
	lv_obj_center(coffee_bean_icon);

	// "Ready to Brew?" title
	lv_obj_t *label = lv_label_create(*view_home);
	lv_label_set_text(label, "Ready to Brew?");
	lv_obj_set_width(label, 300);
	lv_obj_align_to(label, circle, LV_ALIGN_OUT_BOTTOM_MID, 0, 8);
	lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_add_style(label, &font_large, LV_PART_MAIN);
	lv_obj_set_style_text_font(label, &poppins_bold_22, 0);

	// Joke text
	lv_obj_t *joke = lv_label_create(*view_home);
	lv_label_set_text(joke, bad_jokes[sys_rand8_get() % 7]);
	lv_obj_set_width(joke, 300);
	lv_obj_set_style_text_font(joke, &poppins_regular_14, 0);
	lv_obj_set_style_text_align(joke, LV_TEXT_ALIGN_CENTER, 0);
	lv_obj_set_style_text_color(joke, lv_color_hex(0x666666), 0);
	lv_obj_align_to(joke, label, LV_ALIGN_OUT_BOTTOM_MID, 0, 8);

	// Start Brewing button
	lv_obj_t *button = lv_btn_create(*view_home);
	lv_obj_set_size(button, 200, 45);
	lv_obj_align(button, LV_ALIGN_BOTTOM_MID, 0, 0);
	lv_obj_set_style_bg_color(button, coffee_dark, 0);
	lv_obj_set_style_bg_grad_color(button, coffee_light, 0);
	lv_obj_set_style_bg_grad_dir(button, LV_GRAD_DIR_HOR, 0);
	lv_obj_set_style_radius(button, 12, 0);

	// Button event callback
	lv_obj_add_event_cb(button, lv_event_home_brew_cb, LV_EVENT_CLICKED,
			    NULL);

	lv_obj_t *label_button = lv_label_create(button);
	lv_label_set_text(label_button, LV_SYMBOL_PLAY " Start Brewing");
	lv_obj_center(label_button);
}
