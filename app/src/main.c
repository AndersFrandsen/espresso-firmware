#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "ui_thread.h"
#include "sensor_thread.h"
#include "brew_thread.h"
#include "zephyr/kernel/thread.h"
#include "zephyr/kernel/thread_stack.h"

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

#define TOUCH_NODE DT_NODELABEL(touch_irq)

K_THREAD_STACK_DEFINE(ui_stack_area, 4096);
K_THREAD_STACK_DEFINE(sensor_stack_area, 2048);
K_THREAD_STACK_DEFINE(brew_stack_area, 2048);

static struct k_thread ui_thread_data;
static struct k_thread sensor_thread_data;
static struct k_thread brew_thread_data;

static struct gpio_dt_spec touch_irq =
	GPIO_DT_SPEC_GET_OR(TOUCH_NODE, gpios, {0});
static struct gpio_callback touch_callback;

static void touch_isr_callback(const struct device *port,
			       struct gpio_callback *cb, uint32_t pins)
{
	// LOG_INF("Touch ISR.");
	ARG_UNUSED(port);
	ARG_UNUSED(cb);
	ARG_UNUSED(pins);
}

int main(void)
{
	/* Initialize display */
	const struct device *display_dev;
	display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	if (!device_is_ready(display_dev)) {
		LOG_ERR("Device %s is not ready. Exiting..", display_dev->name);
		return 0;
	}

	/* Initialize ADC sensor */
	const struct device *adc_dev;
	adc_dev = DEVICE_DT_GET(DT_NODELABEL(nau7802));
	if (!device_is_ready(adc_dev)) {
		LOG_ERR("Device %s is not ready. Exiting..", adc_dev->name);
		return 0;
	}

	k_tid_t ui_tid = k_thread_create(&ui_thread_data, ui_stack_area,
					 K_THREAD_STACK_SIZEOF(ui_stack_area),
					 ui_thread_entry, (void *)display_dev,
					 NULL, NULL, 5, 0, K_NO_WAIT);
	k_thread_name_set(ui_tid, "ui_thread");

	k_tid_t sensor_tid = k_thread_create(
		&sensor_thread_data, sensor_stack_area,
		K_THREAD_STACK_SIZEOF(sensor_stack_area), sensor_thread_entry,
		(void *)adc_dev, NULL, NULL, 3, 0, K_NO_WAIT);
	k_thread_name_set(sensor_tid, "sensor_thread");

	k_tid_t brew_tid = k_thread_create(
		&brew_thread_data, brew_stack_area,
		K_THREAD_STACK_SIZEOF(brew_stack_area), brew_thread_entry, NULL,
		NULL, NULL, 3, 0, K_NO_WAIT);
	k_thread_name_set(brew_tid, "brew_thread");

	/* Initialize touch IRQ */
	if (gpio_is_ready_dt(&touch_irq)) {
		int err;

		err = gpio_pin_configure_dt(&touch_irq, GPIO_INPUT);
		if (err) {
			LOG_ERR("Failed to configure gpio for interrupt: %d",
				err);
			return 0;
		}

		gpio_init_callback(&touch_callback, touch_isr_callback,
				   BIT(touch_irq.pin));

		err = gpio_add_callback(touch_irq.port, &touch_callback);
		if (err) {
			LOG_ERR("Failed to add touch interrupt callback: %d",
				err);
			return 0;
		}
		err = gpio_pin_interrupt_configure_dt(&touch_irq,
						      GPIO_INT_DISABLE);
		if (err) {
			LOG_ERR("Failed to enable touch interrupt callback: %d",
				err);
			return 0;
		}
	}

	while (1) {
		k_sleep(K_FOREVER);
	}
}
