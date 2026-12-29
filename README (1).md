# Smart Health Monitoring System

An LPC2129-based health monitoring project that reads body temperature and estimates blood oxygen saturation (SpO₂) and heart rate. The readings are displayed on a 16×2 LCD and sent to a PC through UART. LED and buzzer alerts are used for low and critical oxygen conditions.

> **Project / educational use only:** This prototype is not a medical device. Its sensor calculations and alert thresholds are not clinically validated and must not be used for diagnosis or treatment.

## Features

- Temperature measurement using an LM35 sensor and the LPC2129 ADC.
- Red and infrared (IR) signal acquisition using the MAX30102 over I²C.
- Basic software estimates of SpO₂ and heart rate.
- 16×2 LCD display for SpO₂, temperature, time, date, and warning messages.
- UART output for viewing readings in a serial terminal.
- LED and buzzer alert for critical oxygen readings.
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
| LCD | P1.17–P1.23 (4-bit interface; verify wiring against the driver) |

Make sure all modules share a common ground. Check the exact pinout of your MAX30102 breakout board and LCD wiring before powering the circuit.

## Software and tools

- Keil µVision / ARM7 toolchain configured for the LPC2129
- LPC2129 device support and startup files
- Flash Magic (if used to program the board)
- Serial terminal software for UART output

## Working principle

1. The LPC2129 initializes the sensor interfaces, LCD, UART, ADC, I²C, and RTC.
2. The MAX30102 provides red and infrared sensor readings. The program processes these readings to estimate SpO₂ and heart rate.
3. The LM35 produces an analogue voltage proportional to temperature. The LPC2129 reads this voltage through its ADC and calculates the temperature.
4. The LCD displays the measured values and date/time information.
5. The UART interface sends the readings and system status to a computer terminal.
6. When the calculated SpO₂ enters a configured low or critical range, the system displays a warning. The LED and buzzer provide an alert for the critical condition.

## System diagrams

### Block diagram

![Smart Health Monitoring System block diagram](blockdiagram.jpeg)

### System flow

![Smart Health Monitoring System flow diagram](system_flow.jpeg)

## Hardware setup

![Smart Health Monitoring System hardware setup](hardware-setup.jpeg)

## Project output

### LCD output

![LCD output](lcd_output.jpeg)

### UART output – 1

![UART output 1](uart_output1.jpeg)

### UART output – 2

![UART output 2](uart_output2.jpeg)

## Project presentation

The project presentation is available here:

[**View / download the Smart Health Monitoring System presentation (PPT)**](<SHM.pptx.pptx>)

## Output demonstration video

[**Watch the Smart Health Monitoring System output video**](<ouput video.mp4>)

## Source files

The repository contains the embedded C source and header files used by the project, including:

- `main.c` – main application
- `header.h` – common declarations and definitions
- `adc_driver.c` – ADC interface
- `delay.c` – delay routines
- `heart.c` – heart-rate processing
- `i2c_driver.c` – I²C interface
- `lcd_driver.c` – LCD interface
- `lm35.c` – temperature reading
- `max.c` – MAX30102 interface
- `rtc.c` – RTC functions
- `spo2.c` – SpO₂ processing
- `uart_driver.c` – UART interface

## Alert behaviour

The firmware uses the following SpO₂ bands:

| SpO₂ result | Program status |
|---|---|
| 95–100% | Normal status |
| 90–94% | Low oxygen warning |
| Below 90% | Critical warning, LED and buzzer alert |
| 0 / invalid reading | No-finger or invalid-reading message |

These are project demonstration thresholds, not clinical interpretation criteria. Sensor readings can be affected by finger placement, movement, ambient light, and sensor quality.

## Build and upload

1. Open the Keil project or create a project for the LPC2129.
2. Add all required `.c` files to the project.
3. Make sure the project include path contains the folder holding `header.h`.
4. Select the correct LPC2129 device and configure the clock and peripheral settings for your board.
5. Build the project and resolve any compiler errors.
6. Connect the board and program it using your supported programming method.
7. Open a serial terminal with the baud rate configured by the firmware (9600 baud, if unchanged).

Add the Keil project file and any required startup or linker files if you want others to build the firmware directly.

## Implementation notes

- The heart-rate routine requires a controlled and verified MAX30102 sampling interval for meaningful BPM estimates.
- Check that the MAX30102 FIFO is read only when new samples are available.
- Confirm whether the buzzer module is active-high or active-low before connecting it. The firmware should match the actual module.
- Verify the ADC reference voltage and input scaling used for the LM35 temperature calculation.
- Check the LCD wiring and pin mapping against `lcd_driver.c`.
- Do not rely on this prototype for medical decisions.

## Future scope

- Improve signal processing and validate the SpO₂ and heart-rate estimation.
- Add signal-quality checks and handling for missing or invalid readings.
- Add wireless data transfer and remote monitoring.
- Store readings for later review and trend analysis.
- Improve the user interface and alert configuration.

## Authors

1. **Boppana Deepika**
2. **Velligandala Triveni**
3. **Mabbu Vedhvyas**
4. **K. Guru Govardhan**

