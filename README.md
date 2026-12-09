# Adaptive streetlight

At dusk the lamp switches on. At 01:00 it switches off even if the street is still dark. At 05:00 the light sensor takes control again. This PIC18F67K40 team project combines a light-dependent resistor, a clock and an LED output.

## Build the full firmware

Open [Mini_Project.X](firmware/Mini_Project.X) in MPLAB X. Select the PIC18F67K40 target, MPLAB XC8 3.10 and the Microchip PIC18F-K_DFP 1.14.301 device pack, then choose **Clean and Build Project**. On the board, the RF3 button starts the light sensor calibration.

The [main loop](firmware/main.c) brings up the sensor, clock and displays. [ADC.c](firmware/ADC.c) measures the light level and sets the daylight threshold. [time_tracker.c](firmware/time_tracker.c) tracks the calendar and daylight saving time, and corrects the clock from dawn and dusk. The [timer](firmware/timers.c) and [interrupt handler](firmware/interrupts.c) drive the clock. Set `FAST_MODE` in [time_tracker.h](firmware/time_tracker.h) to `1` for a roughly 24-second simulated day or `0` for real time.

## An evening in nine readings

These simulated readings run through the [firmware lamp controller](firmware/LED.c). Outside quiet hours, the lamp switches on below 10 and off above the calibrated daylight threshold. This example sets the daylight threshold to 80. Between those thresholds it holds its previous state, which avoids flicker when the light level changes slightly.

| Time | Sensor reading | Lamp | What happened |
| --- | ---: | --- | --- |
| 17:00 | 90 | Off | Daylight |
| 18:00 | 5 | On | Dusk threshold crossed |
| 18:05 | 60 | On | Reading sits between the two thresholds |
| 00:59 | 5 | On | Last minute before quiet hours |
| 01:00 | 5 | Off | Quiet hours begin |
| 04:59 | 5 | Off | Quiet hours still apply |
| 05:00 | 5 | On | Still dark when quiet hours end |
| 06:00 | 80 | On | Exactly at the upper threshold |
| 06:05 | 81 | Off | Dawn threshold crossed |

## Run it locally

From the repository root, build the [evening demo](demo/evening.c) with a C99 compiler. It feeds each reading into the original controller and checks the output. The example supplies sensor and clock inputs and substitutes two host variables for the PIC registers.

```sh
cc -std=c99 -Ifirmware -Idemo/include firmware/LED.c demo/evening.c -o evening
./evening
```

## Project credits

Developed for the ME3-HECM Mini Project by SuperAwesomeTeam. The integrated firmware includes contributions from William He and Elrige13579. William He contributed the lamp-control module used in the desktop demonstration.
