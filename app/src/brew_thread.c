#include "brew_thread.h"
#include "app_messages.h"
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(brew_thread, LOG_LEVEL_INF);

// Message queue for sending status updates to the UI thread
K_MSGQ_DEFINE(ui_queue, sizeof(app_message_t), 10, 4);

// GPIO nodes for the power switch (pump) and LED
#define LED4_NODE     DT_NODELABEL(led4)
#define POWER_SW_NODE DT_NODELABEL(power_sw)
static const struct gpio_dt_spec power_sw =
	GPIO_DT_SPEC_GET(POWER_SW_NODE, gpios);
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED4_NODE, gpios);

// Expected lower and upper cup weight
#define WEIGHT_LOWER 80
#define WEIGHT_UPPER 250

/**
 * @brief Starts machine pump via power switch
 */
static void start_brew(void)
{
	gpio_pin_set_dt(&power_sw, 1);
	gpio_pin_set_dt(&led, 1);
	LOG_INF("Pump ON");
}

/**
 * @brief Stops machine pump
 */
static void stop_brew(void)
{
	gpio_pin_set_dt(&power_sw, 0);
	gpio_pin_set_dt(&led, 0);
	LOG_INF("Pump OFF");
}

void brew_thread_entry(void *p1, void *p2, void *p3)
{
	app_message_t msg;
	brew_state_t state = STATE_IDLE;

	double target_weight_grams = 0.0;
	double cup_weight = 0.0;
	int64_t brew_start_time = 0;

	// Initialize GPIO
	if (!gpio_is_ready_dt(&power_sw) || !gpio_is_ready_dt(&led)) {
		LOG_ERR("GPIO devices not ready!");
		return;
	}
	gpio_pin_configure_dt(&power_sw, GPIO_OUTPUT_INACTIVE);
	gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

	LOG_INF("Brew thread started. State: IDLE");

	while (1) {
		k_msgq_get(&brew_queue, &msg, K_FOREVER);

		switch (state) {
		case STATE_IDLE:
			if (msg.type == CMD_START_BREW) {
				target_weight_grams = msg.payload.target_weight;
				LOG_INF("Received START command. Target: "
					"%.1fg. Waiting for cup...",
					target_weight_grams);
				state = STATE_WAITING_FOR_CUP;
			}
			break;

		case STATE_WAITING_FOR_CUP:
			if (msg.type == SENSOR_WEIGHT_UPDATE) {
				if (msg.payload.current_weight > WEIGHT_LOWER &&
				    msg.payload.current_weight < WEIGHT_UPPER) {
					cup_weight = msg.payload.current_weight;
					LOG_INF("Cup detected (%.1fg). "
						"Starting brew.",
						cup_weight);
					brew_start_time = k_uptime_get();
					start_brew();

					// Show extraction screen
					app_message_t ui_msg;
					ui_msg.type = UI_SHOW_EXTRACTION;
					k_msgq_put(&ui_queue, &ui_msg,
						   K_NO_WAIT);

					state = STATE_BREWING;
				}
			}
			break;

		case STATE_BREWING:
			if (msg.type == SENSOR_WEIGHT_UPDATE) {
				double coffee_weight =
					msg.payload.current_weight - cup_weight;
				if (coffee_weight < 0) {
					coffee_weight = 0;
				}

				// Send status update to UI
				app_message_t ui_msg;
				ui_msg.type = UI_STATUS_UPDATE;
				ui_msg.payload.status.weight = coffee_weight;
				ui_msg.payload.status.time_ms =
					(uint32_t)(k_uptime_get() -
						   brew_start_time);
				if (k_msgq_put(&ui_queue, &ui_msg, K_NO_WAIT) !=
				    0) {
					LOG_WRN("Failed to queue status "
						"update");
					k_msgq_purge(&ui_queue);
				}

				// Check if target weight is reached
				if (coffee_weight >= target_weight_grams) {
					LOG_INF("Target weight reached: "
						"(%.1fg)",
						coffee_weight);
					stop_brew();
					state = STATE_DONE;
				}
			} else if (msg.type == CMD_STOP_BREW) {
				LOG_INF("Received STOP command.");
				stop_brew();
				state = STATE_DONE;
			}
			break;

		case STATE_DONE: {
			LOG_INF("Brewing complete. Showing completed screen.");

			// Show completed screen
			app_message_t ui_msg;
			ui_msg.type = UI_SHOW_COMPLETED;
			k_msgq_put(&ui_queue, &ui_msg, K_NO_WAIT);
			k_sleep(K_SECONDS(8));

			// Show home screen
			ui_msg.type = UI_SHOW_HOME;
			k_msgq_put(&ui_queue, &ui_msg, K_NO_WAIT);

			LOG_INF("Returning to IDLE state.");
			cup_weight = 0;
			target_weight_grams = 0;
			brew_start_time = 0;
			state = STATE_IDLE;
			break;
		}
		}
	}
}
