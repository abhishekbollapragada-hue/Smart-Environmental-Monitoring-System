# 🌦️ Weather Monitoring System with Clock

> An embedded systems project built on the **LPC2148 ARM7** microcontroller that displays real-time temperature, smoke/gas detection, time, and date on a **128×64 Graphical LCD (GLCD)** — with splash screen, bitmap image rendering, and inbuilt RTC.

---

## 📸 Project Banner

```
  ╔══════════════════════════════════╗
  ║    WEATHER MONITORING  CLOCK     ║
  ╠══════════════════════════════════╣
  ║  TEMPERATURE :  28.5 °C          ║
  ║  SMOKE       :  NO SMOKE         ║
  ║                                  ║
  ║  TIME  →  03:30:20               ║
  ║  DATE  →  06/06/2001             ║
  ╚══════════════════════════════════╝
          (Simulated GLCD output)
```

---

## 📋 Table of Contents

- [Overview](#overview)
- [Hardware Components](#hardware-components)
- [Circuit Diagram](#circuit-diagram)
- [Pin Configuration](#pin-configuration)
- [Software Architecture](#software-architecture)
- [Module Descriptions](#module-descriptions)
- [Working Principle](#working-principle)
- [Project Structure](#project-structure)
- [Build & Flash Instructions](#build--flash-instructions)
- [Display Layout](#display-layout)
- [Authors](#authors)

---

## Overview

This project implements a **real-time weather monitoring station** using the NXP LPC2148 (ARM7TDMI-S) microcontroller. It continuously reads temperature via a **DHT11 sensor** (interfaced through ADC), detects smoke/gas via an **MQ-series sensor** on a digital GPIO pin, and displays all data along with current **time and date** (from the inbuilt RTC) on a **KS0108-based 128×64 GLCD**.

### ✅ Features

- 🌡️ Real-time temperature display (via DHT11 / ADC channel)
- 💨 Smoke/Gas detection with DANGER / NO SMOKE alert
- 🕐 Real-Time Clock (inbuilt RTC of LPC2148) — displays HH:MM:SS
- 📅 Date display — DD/MM/YYYY
- 🖼️ Boot splash screen with bitmap image rendering (stars, logo)
- 📺 128×64 GLCD with dual chip-select (KS0108 controller)
- ⏱️ Microsecond/millisecond/second software delay library
- 🔁 Continuous polling loop with 1-second refresh

---

## Hardware Components

| Component | Description |
|-----------|-------------|
| **LPC2148** | NXP ARM7TDMI-S microcontroller @ 60 MHz (12 MHz crystal × 5 PLL) |
| **DHT11** | Digital humidity & temperature sensor — output read via ADC channel CH0 (P0.28) |
| **MQ-x Smoke Sensor** | Analog gas/smoke sensor with digital output read on **P0.3** |
| **KS0108 GLCD** | 128×64 graphical LCD with two KS0108 controller chips (CS1 / CS2) |
| **Inbuilt RTC** | LPC2148's on-chip Real-Time Clock with 32.768 kHz crystal |
| **Crystal** | 12 MHz system clock, 32.768 kHz RTC clock |
| **Power Supply** | 3.3 V regulated supply for LPC2148 core; 5 V for sensors |

---

## Circuit Diagram

```
                        LPC2148 (LQFP64)
                    ┌────────────────────────┐
                    │                        │
  DHT11 DATA ───────┤ P0.28 (AD0.1 / CH0)   │
                    │                        │
  MQ Sensor OUT ────┤ P0.3  (GPIO Input)     │
                    │                        │
                    │       GLCD Data Bus    │
  GLCD D0-D7 ───────┤ P0.8  – P0.15         │
                    │                        │
  GLCD RS    ───────┤ P0.16                  │
  GLCD RW    ───────┤ P0.17                  │
  GLCD EN    ───────┤ P0.18                  │
  GLCD RST   ───────┤ P0.19                  │
  GLCD CS1   ───────┤ P0.20                  │
  GLCD CS2   ───────┤ P0.21                  │
                    │                        │
  32.768 kHz ───────┤ RTCX1 / RTCX2 (RTC)   │
  12 MHz Xtal ──────┤ XTAL1 / XTAL2          │
                    │                        │
  3.3V VDD  ────────┤ VDD / VDDA             │
  GND       ────────┤ VSS  / VSSA            │
                    └────────────────────────┘


  ┌──────────────────────────────────────────────────────────────┐
  │                     GLCD (128×64 KS0108)                     │
  │  Pin  │ Name │ Connect To                                    │
  │───────┼──────┼───────────────────────────────────────────── │
  │   1   │ VSS  │ GND                                           │
  │   2   │ VDD  │ +5V                                           │
  │   3   │ V0   │ 10kΩ pot (contrast)                           │
  │   4   │ RS   │ P0.16                                         │
  │   5   │ R/W  │ P0.17                                         │
  │   6   │ E    │ P0.18                                         │
  │  7-14 │ DB0-7│ P0.8 – P0.15                                  │
  │  15   │ CS1  │ P0.20                                         │
  │  16   │ CS2  │ P0.21                                         │
  │  17   │ RST  │ P0.19                                         │
  │  18   │ VEE  │ –10V (or contrast pot wiper)                  │
  │  19   │ LED+ │ +5V (via 100Ω resistor)                       │
  │  20   │ LED- │ GND                                           │
  └──────────────────────────────────────────────────────────────┘


  ┌──────────────────────────────────┐
  │          DHT11 Sensor            │
  │  Pin │ Name │ Connect To        │
  │──────┼──────┼─────────────────  │
  │  1   │ VCC  │ +3.3V / +5V       │
  │  2   │ DATA │ P0.28 (ADC CH0)   │
  │  3   │ NC   │ Not Connected     │
  │  4   │ GND  │ GND               │
  └──────────────────────────────────┘
         (4.7kΩ pull-up on DATA line)


  ┌────────────────────────────────────┐
  │         MQ Smoke Sensor            │
  │  Pin │ Name   │ Connect To        │
  │──────┼────────┼─────────────────  │
  │  1   │ VCC    │ +5V               │
  │  2   │ GND    │ GND               │
  │  3   │ DO     │ P0.3 (GPIO Input) │
  │  4   │ AO     │ (Not used)        │
  └────────────────────────────────────┘
         (DO = digital output, HIGH = smoke detected)


  ┌──────────────────────────────────────┐
  │           RTC Clock Circuit          │
  │                                      │
  │  RTCX1 ──┬── 32.768 kHz Crystal ──┐ │
  │           │                        │ │
  │  RTCX2 ──┘                        └─┤ │
  │                                      │
  │  (Crystal connects between RTCX1    │
  │   and RTCX2 pins of LPC2148)        │
  └──────────────────────────────────────┘
```

---

## Pin Configuration

| Signal | LPC2148 Pin | Direction | Notes |
|--------|------------|-----------|-------|
| GLCD_DATA[7:0] | P0.8 – P0.15 | Output | 8-bit parallel data bus (Byte position 8) |
| GLCD_RS | P0.16 | Output | Register Select (0=Cmd, 1=Data) |
| GLCD_RW | P0.17 | Output | Read/Write (always Write=0 in this project) |
| GLCD_EN | P0.18 | Output | Enable strobe |
| GLCD_RST | P0.19 | Output | Reset (active LOW) |
| GLCD_CS1 | P0.20 | Output | Chip Select 1 (left half, columns 0–63) |
| GLCD_CS2 | P0.21 | Output | Chip Select 2 (right half, columns 64–127) |
| ADC CH0 | P0.28 | Input (analog) | DHT11 / temperature sensor input |
| MQ Sensor | P0.3 | Input (digital) | Smoke sensor digital output |
| RTC XTAL | RTCX1/RTCX2 | — | 32.768 kHz crystal |
| SYS XTAL | XTAL1/XTAL2 | — | 12 MHz crystal |

---

## Software Architecture

```
Main_File.c
│
├── InitRTC()           → rtc.c       — Set initial time/date registers
├── InitGLCD()          → glcd.c      — Reset + init KS0108 GLCD
├── Interrupt_Enable()  → interrupt.c — Enable required interrupt vectors
├── Initkpm()           → KPM.c       — Keypad/peripheral module init
├── Init_Temp()         → Temperature.c → ADC.c — Configure ADC on P0.28
├── Init_Smoke()        → Smoke.c     — Configure P0.3 as GPIO input
│
└── while(1) loop
    ├── Temp()          → Read ADC → convert to temperature float
    ├── Smoke()         → Read P0.3 → return 0/1
    ├── StrGLCD()       → Display strings on GLCD pages
    ├── FloatGLCD()     → Display float values on GLCD
    └── TIME_RTC()      → Read RTC registers → format & display HH:MM:SS / DD/MM/YYYY
```

### Clock Configuration

```c
#define FOSC       12000000       // 12 MHz crystal
#define CCCLK      5 * FOSC       // 60 MHz CPU clock (PLL × 5)
#define PPCLK      CCCLK / 4      // 15 MHz peripheral clock
#define PREINT_VAL ((PPCLK/32768)-1)
#define PREFRAC_VAL (PPCLK - ((PREINT_VAL+1)*32768))
// CCR = 0x01 → start RTC
```

---

## Module Descriptions

### `Main_File.c`
Entry point. Initializes all peripherals, displays splash screen, then enters the main polling loop to continuously update temperature, smoke status, and RTC time/date on the GLCD.

### `Temperature.c` / `ADC.c`
Initializes ADC0 on P0.28 (PINSEL1 configured for ADC function). `Read_ADC(CH0)` performs a single conversion, reads the 10-bit result from `AD0GDR`, converts to voltage (0–3.3V range), and the calling code scales it to °C. Temperature formula: `temp = ADC_voltage × 100`.

### `Smoke.c`
Configures P0.3 as a digital input (CLRBIT on IODIR0). `Smoke()` reads the bit via `READBIT(IOPIN0, MQ)`. Returns 1 (DANGER) when smoke is detected, 0 (NO SMOKE) otherwise.

### `rtc.c`
Sets initial values for the inbuilt RTC registers (SEC, MIN, HOUR, DOM, MONTH, YEAR). `TIME_RTC()` reads these registers, formats them into `HH:MM:SS` and `DD/MM/YYYY` strings, and displays them on GLCD pages 6–7.

### `glcd.c`
Full driver for the 128×64 dual-chip KS0108 GLCD:
- `InitGLCD()` — hardware reset + command initialization
- `CmdGLCD()` — send command byte
- `WriteGLCD()` — send data byte  
- `StrGLCD()` — render a string across chip boundaries
- `FloatGLCD()` — render floating-point values
- `GLCD_Fill_Screen()` — clear or fill entire display
- `ShowImage()` / `ShowImage_PSPK()` — render bitmap splash images from `images.c`
- `ChipSelect()` — manage CS1/CS2 for left/right halves

### `ADC.c`
Configures and reads from LPC2148's ADC0. Uses `AD0CR` (PDN bit, clock divider, channel select) and reads `AD0GDR` for the conversion result.

### `delay.c`
Software delay routines: `delay_us()`, `delay_ms()`, `delay_s()` — calibrated for 60 MHz CPU clock.

### `interrupt.c`
Enables VIC (Vectored Interrupt Controller) for required interrupt sources.

### `KPM.c`
Keypad/peripheral module initialization (reserved for future input expansion).

### `images.c`
Contains 2D byte arrays for bitmap splash images (PSPK logo, stars, sun) rendered via `ShowImage()` on the GLCD.

---

## Working Principle

1. **Power On** → Splash screen (PSPK logo + stars bitmap) displayed for ~1 second
2. **Main Loop**:
   - `Temp()` triggers ADC conversion on CH0 → returns float temperature in °C
   - `Smoke()` reads P0.3 → 1 = DANGER, 0 = NO SMOKE
   - GLCD pages 0–1: Title bar ("WEATHER MONITORING / CLOCK")
   - GLCD page 3: `TEMPERATURE : XX.X`
   - GLCD page 4: `SMOKE : DANGER` or `SMOKE : NO SMOKE`
   - GLCD pages 6–7: `TIME HH:MM:SS` and `DATE DD/MM/YYYY`
   - 1-second delay → repeat

---

## Project Structure

```
Weather_Monitoring_System/
│
├── README.md
│
├── src/
│   ├── Main_File.c       ← Entry point, main loop
│   ├── Temperature.c     ← Temperature read via ADC
│   ├── ADC.c             ← LPC2148 ADC0 driver
│   ├── Smoke.c           ← MQ smoke sensor digital read
│   ├── rtc.c             ← Inbuilt RTC init & display
│   ├── glcd.c            ← 128×64 KS0108 GLCD driver
│   ├── images.c          ← Bitmap splash screen data
│   ├── delay.c           ← us / ms / s delay routines
│   ├── interrupt.c       ← VIC interrupt configuration
│   ├── KPM.c             ← Keypad/peripheral module
│   └── lcd.c             ← (16×2 LCD support, reserved)
│
├── include/
│   ├── headers.h         ← Master include aggregator
│   ├── types.h           ← Custom typedefs (u8, u32, f32, s8...)
│   ├── defines.h         ← Bit manipulation macros
│   ├── CFG_PINS.h        ← PINSEL configuration macro
│   ├── glcd.h            ← GLCD function prototypes
│   ├── glcd_defines.h    ← GLCD page/col/chip constants
│   ├── adc.h             ← ADC function prototypes
│   ├── adc_defines.h     ← ADC register bit definitions
│   ├── smoke.h           ← Smoke sensor (MQ pin = P0.3)
│   ├── rtc.h             ← RTC function prototypes
│   ├── temperature.h     ← Temperature function prototypes
│   ├── delay.h           ← Delay function prototypes
│   ├── interrupt.h       ← Interrupt function prototypes
│   ├── kpm.h             ← KPM function prototypes
│   ├── kpm_defines.h     ← KPM constants
│   └── lcd.h             ← LCD function prototypes
│
└── keil_project/
    ├── Weather_Monitoring_System.uvproj  ← Keil MDK project file
    └── Weather_Monitoring_System.uvopt   ← Keil options file
```

---

## Build & Flash Instructions

### Prerequisites

- **Keil MDK-ARM** (µVision 4 or 5) — [keil.com/mdk5](https://www.keil.com/mdk5)
- **ARM-RVCT** or **GCC ARM** toolchain (configured in Keil)
- **Flash Magic** or **LPC-ISP** tool for UART flashing
- USB-to-UART (FTDI / CP2102) for ISP programming

### Steps

1. **Open Project**: Open `keil_project/Weather_Monitoring_System.uvproj` in Keil µVision
2. **Select Target**: Ensure target device is **LPC2148** (NXP ARM7)
3. **Build**: Press `F7` or `Project → Build Target`
4. **Output**: `.hex` file generated in `keil_project/` or `Objects/`
5. **Flash**:
   - Connect USB-UART to LPC2148 UART0 (P0.0 TX, P0.1 RX)
   - Pull P0.14 (ISP pin) LOW during reset to enter bootloader mode
   - Open **Flash Magic**, select LPC2148, baud 9600, load `.hex`
   - Click **Start** to flash
6. **Run**: Release P0.14 (set HIGH) and reset — system starts

---

## Display Layout

```
Page 0:  [  WEATHER MONITORING  ]
Page 1:  [  *****  CLOCK *****  ]
Page 2:  [                      ]
Page 3:  [ TEMPERATURE :  28.5  ]
Page 4:  [ SMOKE :     NO SMOKE ]
Page 5:  [                      ]
Page 6:  [ TIME      03:30:20   ]
Page 7:  [ DATE      06/06/2001 ]
```

Each page = 8 pixels tall. Full display = 8 pages × 128 columns.

---

## License

This project is developed for educational purposes. All hardware schematics, firmware, and documentation are original work of the authors.

---

*Built with ❤️ on LPC2148 | ARM7TDMI-S | Keil MDK*
