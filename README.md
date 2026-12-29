# Virtual Spike-Alert State Machine (Wokwi)

A zero-budget browser simulation of a microcontroller spike-alert monitor built on Arduino Uno in Wokwi. It reads a simulated analog sensor (`A0`), rejects single-sample glitches using a 3-count debounce rule, drives green/red status LEDs, and streams CSV-formatted telemetry over UART Serial.

## Simulation Link
- Wokwi Project: https://wokwi.com/projects/484710034394310657

## Screenshot
![Wokwi Circuit and Serial Monitor](screenshots/wokwi-monitor.png)

## How It Works
- **Input:** Potentiometer on `A0` (`0–1023`) representing a simulated analog signal.
- **Debounce / State Machine:** Increments `highCount` when `value >= 700` and resets it to `0` on any lower reading so isolated glitches do not trigger an alarm. Once `highCount >= 3`, `alarmActive` turns on the red LED (`pin 9`) and switches off the green LED (`pin 8`).
- **Telemetry:** Logs `time_ms,sensor_value,high_count,state` at `9600` baud.

## Edge Cases Tested
1. **Normal baseline:** Kept input below `700`; green LED stayed active and Serial reported `NORMAL`.
2. **Single-sample glitch rejection:** Briefly spiked input above `700` and returned it below threshold; `highCount` reset to `0` without triggering `ALERT`.
3. **Sustained spike trigger:** Held input at or above `700` for 3 consecutive samples; switched to `ALERT` and lit the red LED.
4. **Recovery:** Lowered input below `700`; returned to `NORMAL`.

## Limitations & Scope
- Uses a potentiometer rather than real microvolt-scale EEG electrodes.
- Real biosignal hardware requires an analog front-end (instrumentation amplification, anti-aliasing/notch filtering, and isolation) before microcontroller ADC sampling.
