#ifndef LV_UI_COMPLETED_H
#define LV_UI_COMPLETED_H

#include <lvgl.h>

void lv_ui_completed_init(lv_obj_t *parent, lv_obj_t **view_completed);
void lv_ui_completed_set_results(double weight, uint32_t time_ms);

#endif // !LV_UI_COMPLETED_H
