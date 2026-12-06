# STM32G4 FOC Motor Controller

[![CI](https://github.com/Logan-Sauerwald/stm32g4-foc/actions/workflows/ci.yml/badge.svg)](https://github.com/Logan-Sauerwald/stm32g4-foc/actions/workflows/ci.yml)

Field-oriented control (FOC) for a gimbal BLDC motor, written from scratch
on an STM32G431. The goal is a full current-loop controller with a
documented tuning process: from open-loop commutation through d/q current
control, verified on a scope.

**Status:** Phase 0 complete (build system, unit tests, CI); hardware bring-up underway.

## Hardware

- **MCU:** Nucleo-G431RB (Cortex-M4F, 170 MHz, hardware FPU and CORDIC)
- **Power stage:** X-NUCLEO-IHM07M1 (L6230 driver, 3-shunt current sensing)
- **Motor:** iPower GM2804 gimbal BLDC with AS5048A magnetic encoder

## Approach

- FOC stack written by hand: no ST Motor Control Workbench or other code generation
- Register-level peripheral drivers on CMSIS, not the ST HAL
- Hardware-independent control math unit-tested on the host PC
- Bare-metal foreground/background architecture

## Repository layout

| Folder | Contents |
| --- | --- |
| `core/` | Control math: transforms, SVPWM, PI controllers (host + target) |
| `drivers/` | Register-level TIM1, ADC, SPI, UART drivers |
| `app/` | Entry point, interrupts, state machine |
| `platform/` | Startup code, linker script, clock setup, CMSIS |
| `tests/` | Unity unit tests for `core/` |
| `sim/` | Motor model and loop tuning |
| `docs/` | Requirements, diagrams, tuning notes |

## Building

## Building

Requires CMake 3.25+, Ninja, and gcc. After cloning, fetch submodules:

```bash
git submodule update --init
```

## Testing

Configure, build, and run all unit tests on the host:

```bash
cmake --workflow --preset host
```

## Roadmap

- [ ] **Phase 0** — Build system, unit tests, static analysis, CI
- [ ] **Phase 1** — Open-loop commutation with center-aligned PWM and SVPWM
- [ ] **Phase 2** — Encoder + voltage-mode FOC with velocity and position loops
- [ ] **Phase 3** — Current-loop FOC: ADC sampling at PWM center, d/q current PI loops
- [ ] **Phase 4** — System identification and Bode plots, command interface, write-up

## License

MIT
