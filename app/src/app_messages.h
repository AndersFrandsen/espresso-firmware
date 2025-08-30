#ifndef APP_MESSAGES_H
#define APP_MESSAGES_H

#include <zephyr/kernel.h>

typedef enum {
	CMD_START_BREW,
	CMD_STOP_BREW,
	SENSOR_WEIGHT_UPDATE,
	UI_STATUS_UPDATE,
	UI_SHOW_EXTRACTION,
	UI_SHOW_COMPLETED,
	UI_SHOW_HOME
} message_type_t;

typedef struct {
	message_type_t type;
	union {
		double target_weight;
		double current_weight;
		struct {
			double weight;
			uint32_t time_ms;
		} status;
	} payload;
} app_message_t;

extern struct k_msgq brew_queue;
extern struct k_msgq ui_queue;

#endif // APP_MESSAGES_H
