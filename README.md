# Electronic Braking — Model-Based Design (Simulink → Embedded Coder → STM32F407)

![MATLAB/Simulink](https://img.shields.io/badge/MATLAB%2FSimulink-R2025a-orange)
![Embedded Coder](https://img.shields.io/badge/Embedded%20Coder-ERT%20(ert.tlc)-blue)
![Target](https://img.shields.io/badge/Target-STM32F407%20(Cortex--M4F)-brightgreen)
![Language](https://img.shields.io/badge/Code-C%20(auto--generated)-lightgrey)
![On-target](https://img.shields.io/badge/On--target-STM32F407%20validated-success)
![License](https://img.shields.io/badge/License-MIT-yellow)

A **Model-Based Design (MBD)** demonstration of an electronic brake-by-wire signal-processing function, taken from a Simulink model to generated C running on an STM32F407:

> **Simulink model → Embedded Coder code generation (`ert.tlc`, ARM Cortex-M, `real_T = float`) → STM32F407 HAL integration.**

The function reads the brake pedal via ADC, smooths it with a discrete IIR filter, maps it through a 1-D lookup table to a **progressive (non-linear) braking command**, and drives a PWM output for the brake actuator.

---

## Table of contents
- [Why this project](#why-this-project)
- [Signal-processing chain](#signal-processing-chain)
- [Simulink model](#simulink-model)
- [Result](#result)
- [Embedded integration](#embedded-integration)
- [Engineering notes (bugs fixed)](#engineering-notes-bugs-fixed)
- [Repository layout](#repository-layout)
- [Build &amp; run](#build--run)
- [License](#license)

---

## Why this project

It exercises the full MBD chain on a safety-relevant chassis function: a Simulink model with realistic blocks (discrete filter, lookup table), automatic C generation tuned for an embedded target, and bare-metal integration on an STM32F407 with ADC, timers and PWM. It also shows debugging of generated code at the type and memory level.

---

## Signal-processing chain

```
 Pedal (ADC PA1) ──► scale 0–100% ──► Discrete IIR filter ──► 1-D lookup table ──► clamp 0–100% ──► PWM (TIM3/PA6)
   Ban_Dap_Phanh                       (noise smoothing)        (progressive map)      Lenh_Phanh        brake actuator
```

The control task runs at **100 Hz** from a TIM2 interrupt.

---

## Simulink model

Target: ERT (`ert.tlc`), ARM Cortex-M, `real_T` mapped to **float** (32-bit).

| Block | Configuration |
|-------|---------------|
| Inport `Ban_Dap_Phanh` | brake pedal, float, 0–100 % |
| Discrete IIR Filter | `H(z) = 0.5·z / (z − 0.5)` → difference equation `y[n] = 0.5·y[n-1] + x[n]` (smooths pedal noise) |
| 1-D Lookup Table | 6 breakpoints `bp = [0 20 40 60 80 100]`, table `= [0 8 25 50 75 100]` |
| Outport `Lenh_Phanh` | brake command, float, 0–100 % |

The lookup table is the heart of the function: it shapes a **progressive braking feel** — gentle at low pedal travel, stronger near the end — instead of a 1:1 response.

---

## Result

![Progressive braking map](docs/img/braking_map.png)

The generated lookup-table mapping is clearly non-linear: e.g. 20 % pedal → 8 % brake (gentle), while 60 % pedal → 50 % and full pedal → 100 %. This gives a more controllable, comfortable braking response than a linear map.

---

## Embedded integration

`Core/Src/main.c` (`control_tick`, 100 Hz):

```c
adc_raw = HAL_ADC_GetValue(&hadc1);
Phanh_Dien_Tu_U.Ban_Dap_Phanh = (real_T)adc_raw * 100.0f / 4095.0f; // ADC → 0..100 %
Phanh_Dien_Tu_step();                                               // run generated model
cmd = Phanh_Dien_Tu_Y.Lenh_Phanh;                                   // brake command
// clamp 0..100, convert to PWM duty on TIM3 CH1 (PA6)
```

### STM32F407 configuration
- Clock 72 MHz (HSE 8 MHz, PLLM=4, PLLN=72); APB1 timer 72 MHz.
- **TIM2**: 100 Hz time base, interrupt enabled (control tick).
- **TIM3**: PWM CH1 on **PA6** (brake actuator command).
- **ADC1**: **PA1**, 12-bit, software trigger (brake pedal sensor / potentiometer).

---

## Engineering notes (bugs fixed)

Real debugging of generated/integrated code — good interview talking points:

- **`rtwtypes.h`**: `typedef double real_T` → `typedef float real_T`, so the model uses the Cortex-M4 hardware FPU (single precision) instead of slow software-emulated doubles.
- **Lookup array size**: corrected a `[11]` vs `[6]` size mismatch in the generated header.
- **ADC timing in ISR**: switched `HAL_ADC_PollForConversion` to a non-blocking pattern suitable for the 100 Hz control interrupt.
- Cleaned stray null bytes / truncated comment blocks in the generated files.

---

## Repository layout

```
.
├── README.md
├── Phanh_Dien_Tu.ioc              # STM32CubeMX configuration
├── CMakeLists.txt                 # SimulinkCode added under user section
├── Core/                          # main.c with the integrated model + control tick
├── Drivers/                       # STM32 HAL + CMSIS (regenerate from .ioc — git-ignored)
├── SimulinkCode/                  # Embedded Coder output
│   ├── Phanh_Dien_Tu.c / .h
│   ├── Phanh_Dien_Tu_data.c       # lookup-table data
│   └── rtwtypes.h                 # real_T = float (fixed)
└── docs/img/                      # result plot
```

---

## Build & run

> The HAL `Drivers/` and `cmake/stm32cubemx/` are auto-generated and git-ignored to keep the repo lean. After cloning, open `Phanh_Dien_Tu.ioc` in STM32CubeMX and **Generate Code** once to restore them, then build.

1. Open the `.ioc` in CubeMX (Toolchain = **CMake**), **Generate Code**.
2. Build with the CMake/arm-none-eabi toolchain in VSCode and flash with ST-Link.
3. Turn the pedal potentiometer (PA1) and observe the PWM brake command on PA6 follow the progressive map.

---

## License

Released under the [MIT License](LICENSE).
