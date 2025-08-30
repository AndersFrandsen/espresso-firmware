#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(brew_thread, LOG_LEVEL_INF);

#define WEIGHT_LOWER	    80
#define WEIGHT_UPPER	    250
#define WEIGHT_TARGET_DELTA 38

#define LED4_NODE     DT_NODELABEL(led4)
#define POWER_SW_NODE DT_NODELABEL(power_sw)

static const struct gpio_dt_spec power_sw =
	GPIO_DT_SPEC_GET(POWER_SW_NODE, gpios);
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED4_NODE, gpios);

void brew_thread_entry(void *p1, void *p2, void *p3)
{
	LOG_INF("Brew Thread started.");

	/* Initialize Load switch */
	if (gpio_is_ready_dt(&power_sw)) {
		int err;
		err = gpio_pin_configure_dt(&power_sw, GPIO_OUTPUT_ACTIVE);
	}

	/* Initialize LED */
	if (gpio_is_ready_dt(&led)) {
		int err;
		err = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
	}

	while (1) {
		k_msleep(1000);
	}
}

static void start_brew(void)
{
	gpio_pin_set_dt(&power_sw, 1);
	gpio_pin_set_dt(&led, 1);
}

static void stop_brew(void)
{
	gpio_pin_set_dt(&power_sw, 0);
	gpio_pin_set_dt(&led, 0);
}

void abort_brew(void)
{
	LOG_INF("Brewing aborted.");
}
