# Firmware

Zephyr RTOS application for the Rocket Gravimetric Espresso project. Three threads coordinate via message queues to read a loadcell ADC, turn the pump on/off via load switch, and render a touch UI on the 2.8" capacitive TFT.

![State Machine and UI transitions](diagram.png)

The brew thread handles most logic, and has a state machine depicted on the diagram.

The state machine transitions from `STATE_IDLE` to `STATE_WAITING_FOR_CUP` when a `CMD_START_BREW` message is received.

`STATE_WAITING_FOR_CUP` self-loops on `SENSOR_WEIGHT_UPDATE` message, transitions to `STATE_BREWING` when cup range is detected.

`STATE_BREWING` turns on the pump, self-loops on `SENSOR_WEIGHT_UPDATE`, transitions to `STATE_DONE` when `coffee_weight >= target_weight`.

Then `STATE_DONE` back to `STATE_IDLE`.

The first two UI transitions are handled by user touch callbacks, and the last three are driven by message queue from the brew thread.

## Build

Requires [nRF Connect SDK](https://github.com/nrfconnect/sdk-nrf) v2.7.0 (based on [Zephyr RTOS](https://zephyrproject.org/)). Build with `west` from the `/firmware` directory:

```bash
make init           # west update
make build-xiao     # west build -b xiao_custom_pcb app
make flash-xiao     # west flash -r uf2
```

## Example Log

Serial output from a brew cycle, reaching 36g in ~32s:

```
*** Booting nRF Connect SDK v2.7.0-5cb85570ca43 ***
*** Using Zephyr OS v3.6.99-100befc70c74 ***
 [00:00:01.037,261] <inf> sensor_thread: Tare sensor.
 [00:21:10.652,038] <inf> brew_thread: Received START command. Target: 36.0g. Waiting for cup...
 [00:21:18.293,548] <inf> brew_thread: Cup detected (213.9g). Starting brew.
 [00:21:18.293,548] <inf> brew_thread: Pump ON
 [00:21:50.713,548] <inf> brew_thread: Target weight reached: (36.0g)
 [00:21:50.713,548] <inf> brew_thread: Pump OFF
 [00:21:50.914,873] <inf> brew_thread: Brewing complete. Showing completed screen.
 [00:21:58.948,136] <inf> brew_thread: Returning to IDLE state.
```
