# Adaptive streetlight

At dusk the lamp switches on. At 01:00 it switches off even if the street is still dark. At 05:00 the light sensor takes control again. This PIC18F67K40 team project combines a light-dependent resistor, a clock and an LED output.

## An evening in nine readings

These are simulated sensor readings run through an early version of the actual [lamp controller](firmware/LED.c). In this version the lamp turns on below 40 and turns off above 80. Between those thresholds it holds its previous state, which avoids flicker when the light level changes slightly.

| Time | Sensor reading | Lamp | What happened |
| --- | ---: | --- | --- |
| 17:00 | 90 | Off | Daylight |
| 18:00 | 35 | On | Dusk threshold crossed |
| 18:05 | 60 | On | Reading sits between the two thresholds |
| 00:59 | 20 | On | Last minute before quiet hours |
| 01:00 | 20 | Off | Quiet hours begin |
| 04:59 | 20 | Off | Quiet hours still apply |
| 05:00 | 20 | On | Still dark when quiet hours end |
| 06:00 | 80 | On | Exactly at the upper threshold |
| 06:05 | 81 | Off | Dawn threshold crossed |

## Run it locally

From the repository root, build the [evening demo](demo/evening.c) with a C99 compiler. It feeds each reading into the original controller and checks the output. Two small headers stand in for the PIC registers and clock.

```sh
cc -std=c99 -Ifirmware -Idemo/include firmware/LED.c demo/evening.c -o evening
./evening
```

## Project credits

Developed for the ME3-HECM Mini Project by SuperAwesomeTeam. William He contributed the lamp-control module shown here. The full team firmware later added sensor-calibrated thresholds, calendar and daylight-saving logic, and an accelerated clock for bench testing.
