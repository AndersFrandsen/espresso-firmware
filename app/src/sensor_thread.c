#include "app_messages.h"
#include <zephyr/kernel.h>
#include "../../../modules/nau7802_loadcell/drivers/sensor/nau7802_loadcell/nau7802_loadcell.h"
#include "syscalls/sensor.h"
#include "zephyr/drivers/sensor.h"
#include <zephyr/logging/log.h>
#include "math.h"

LOG_MODULE_REGISTER(sensor_thread, LOG_LEVEL_INF);

// Message queue for sending sensor values to the UI thread
K_MSGQ_DEFINE(brew_queue, sizeof(app_message_t), 10, 4);

double zero_offset;

static void tare_sensor(const struct device *dev)
{
	LOG_INF("Tare sensor.");

	struct sensor_value force;
	int ret = sensor_sample_fetch(dev);
	if (ret != 0) {
		LOG_ERR("ret: %d, Sensor sample update error", ret);
	}
	ret = sensor_channel_get(dev, SENSOR_CHAN_FORCE, &force);
	if (ret != 0) {
		LOG_ERR("ret: %d, Cannot read NAU7802 force channel.", ret);
	}
	zero_offset = sensor_value_to_double(&force);
}

static double process_sensor_value(const struct device *dev)
{
	struct sensor_value force;
	int ret;

	ret = sensor_sample_fetch(dev);
	if (ret != 0) {
		LOG_ERR("ret: %d, Sensor sample update error", ret);
		return ret;
	}

	ret = sensor_channel_get(dev, SENSOR_CHAN_FORCE, &force);
	if (ret != 0) {
		LOG_ERR("ret: %d, Cannot read NAU7802 force channel.", ret);
		return ret;
	}

	return fabs((sensor_value_to_double(&force) - zero_offset) / 1395.2);
}

void sensor_thread_entry(void *p1, void *p2, void *p3)
{
	const struct device *adc_dev = (const struct device *)p1;
	LOG_INF("Sensor Thread started with ADC device: %s", adc_dev->name);

	k_msleep(2000);
	tare_sensor(adc_dev);

	app_message_t msg;
	msg.type = SENSOR_WEIGHT_UPDATE;

	double ret;

	while (1) {

		ret = process_sensor_value(adc_dev);
		if (ret > 0.5) {
			msg.payload.current_weight = ret;
			if (k_msgq_put(&brew_queue, &msg, K_NO_WAIT) != 0) {
				LOG_WRN("Failed to queue weight update");
				k_msgq_purge(&brew_queue);
			}
		}

		k_msleep(200);
	}
}
