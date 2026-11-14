# core

Hardware-independent FOC math: Clarke/Park transforms, SVPWM, PI controllers,
angle utilities.

Compiled for both the STM32 and the host PC (unit tests).

**Rule:** nothing in here may include STM32 or CMSIS headers. The build
system enforces this.
