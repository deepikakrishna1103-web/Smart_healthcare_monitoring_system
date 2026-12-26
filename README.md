# Smart Health Monitoring System

An LPC2129-based health monitoring project that reads body temperature and estimates blood oxygen saturation (SpO₂) and heart rate. The readings are displayed on a 16×2 LCD and sent to a PC through UART. LED and buzzer alerts are used for low and critical oxygen conditions.

> **Project / educational use only:** This prototype is not a medical device. Its sensor calculations and alert thresholds are not clinically validated and must not be used for diagnosis or treatment.

## Features

- Temperature measurement using an LM35 sensor and the LPC2129 ADC.
- Red and infrared (IR) signal acquisition using the MAX30102 over I²C.
- Basic software estimates of SpO₂ and heart rate.
- 16×2 LCD display for SpO₂, temperature, time, date, and warning messages.
- UART output for viewing readings in a serial terminal.
- Active-low LED and buzzer alert for critical oxygen readings.
- LPC2129 RTC time and date display.

## Hardware

- LPC2129 development board
- MAX30102 pulse oximeter module
- LM35 temperature sensor
- 16×2 LCD (4-bit interface)
- LED
- Buzzer
- Jumper wires and suitable power supply

## Pin connections

| Module / signal | LPC2129 connection |
|---|---|
| MAX30102 SCL | P0.2 |
| MAX30102 SDA | P0.3 |
| MAX30102 VCC | 3.3 V (check your module specifications) |
| MAX30102 GND | GND |
| LM35 output | P0.28 / ADC input |
| LM35 VCC | 5 V (check sensor/module specifications) |
| LM35 GND | GND |
| UART TX | P0.0 |
| UART RX | P0.1 |
| LED | P0.17 (active-low) |
| Buzzer control | P0.18 |
| LCD | P1.19–P1.23 (4-bit interface; verify wiring against the driver) |

Make sure all modules share a common ground. Check the exact pinout of your MAX30102 breakout board and LCD wiring before powering the circuit.

## Software and tools

- Keil µVision / ARM7 toolchain configured for the LPC2129
- LPC2129 device support and startup files
- Flash Magic (if used to program the board)
- Serial terminal software for UART output

## Source files

Keep the project source files in the repository, for example:

```text
.
├── README.md
├── .gitignore
├── header.h
├── maincode.c
├── delay.c
├── lcd_driver.c
├── uart.c
├── adc_driver.c
├── i2c_driver.c
├── rtc.c
├── lm35.c
├── max.c
├── spo2.c
└── heart.c
```

The exact filenames may differ in your Keil project. Update this list if you rename or add files.

## Build and upload

1. Open the Keil project (`.uvproj` / `.uvprojx`) or create a project for the LPC2129.
2. Add all required `.c` files to the project.
3. Make sure the project include path contains the folder holding `header.h`.
4. Select the correct LPC2129 device and configure the clock and peripheral settings for your board.
5. Build the project and resolve any compiler errors.
6. Connect the board and program it using your supported programming method.
7. Open a serial terminal with the baud rate configured by the firmware (currently 9600 baud).

Do not upload generated build output such as object files or compiled binaries unless you intentionally want to publish a release.

## Alert behaviour

The current firmware uses these SpO₂ bands:

| SpO₂ result | Display / action |
|---|---|
| 95–100% | Normal status |
| 90–94% | Low oxygen warning on LCD |
| Below 90% | Critical warning, LED and buzzer alert |

A zero or invalid SpO₂ result is treated as an invalid / no-finger reading in the current main program.

## Important implementation notes

- The current heart-rate routine assumes a known sample interval. The MAX30102 FIFO must be read at a controlled and verified sampling rate for BPM values to be meaningful.
- Check that the MAX30102 FIFO is not being read repeatedly without confirming that a new sample is available.
- Confirm whether the buzzer module is active-high or active-low before connecting it. The current main program assumes active-high control on P0.18.
- The current temperature conversion assumes a 10-bit ADC result and a 3.3 V ADC reference. Verify the actual board ADC reference and input scaling.
- Check the LCD wiring and pin mapping against `lcd_driver.c`.
- Do not rely on this prototype for medical decisions.

## Repository contents

Add your Keil project file and any required startup / linker files if you want others to build the firmware directly. Do not commit personal files, IDE temporary files, or generated build artifacts.

## Authors

Add your team members' names and project/course details here.
