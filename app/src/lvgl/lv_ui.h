#ifndef LV_UI_H
#define LV_UI_H

#include "font/lv_font.h"
#include <lvgl.h>

LV_FONT_DECLARE(poppins_bold_16);
LV_FONT_DECLARE(poppins_bold_22);
LV_FONT_DECLARE(poppins_bold_28);
LV_FONT_DECLARE(poppins_regular_14);
LV_FONT_DECLARE(poppins_regular_16);
LV_FONT_DECLARE(fa_icons_20);
LV_FONT_DECLARE(fa_icons_28);

#define FA_SYMBOL_WEIGHT    "\xEF\x97\x8D" /* 0xf5cd */
#define FA_SYMBOL_STOPWATCH "\xEF\x8B\xB2" /* 0xf2f2 */
#define FA_SYMBOL_MUG	    "\xEF\x83\xB4" /* 0xf0f4 */

void lv_ui_init(void);
void lv_ui_view_create(lv_obj_t *parent, lv_obj_t **view);
lv_obj_t *create_title_label(lv_obj_t *parent, const char *text);

extern lv_obj_t *label_weight;
extern lv_obj_t *label_time;
extern lv_style_t color_red;
extern lv_color_t color_black;
extern lv_style_t font_large;
extern lv_style_t font_medium;

extern void lv_event_home_brew_cb(lv_event_t *e);
extern void lv_event_adjustment_go_cb(lv_event_t *e);
extern void lv_event_extraction_abort_cb(lv_event_t *e);

enum ground_dose {
	TEN = 10,
	ELEVEN,
	TWELVE,
	THIRTEEN,
	FOURTEEN,
	FIFTEEN,
	SIXTEEN,
	SEVENTEEN,
	EIGHTEEN,
	NINETEEN,
	TWENTY
};

enum brew_ratio {
	ONE_TO_ONE = 1,
	ONE_TO_TWO,
	ONE_TO_THREE
};

extern enum ground_dose chosen_dose;
extern enum brew_ratio chosen_ratio;

#endif // LV_UI_H
