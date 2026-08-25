# STM32L0-BareMetal-Drivers
# STM32L0 Bare-Metal Drivers

Hand-written C drivers for STM32L031 (ARM Cortex-M0+), 
directly from the Reference Manual (RM0377). No HAL, no libraries.

## Contents
- GPIO driver (Init / Read / Write / Toggle / Alternate Function)
- PWM driver (TIM2) - configurable PSC / ARR / CCR
- DC Motor speed control (0-100%)
- Servo motor driver (angle → µs pulse)

## Registers used
CR1, CCMR1, CCER, PSC, ARR, CCR1, EGR, MODER, OTYPER, PUPDR, AFR

## Lesson learned
PWM is ratios; servo control is absolute time. 
A wrong clock assumption (4MHz vs 32MHz) killed the servo signal 
until measured and fixed.
