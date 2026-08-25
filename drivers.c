#include <stdint.h>

#define TIM2_BASE 0x40000000
#define GPIOA 0x50000000

#define TIM2_CR1   (*(volatile uint32_t*)(TIM2_BASE + 0x00))
#define TIM2_EGR   (*(volatile uint32_t*)(TIM2_BASE + 0x14))
#define TIM2_CCMR1 (*(volatile uint32_t*)(TIM2_BASE + 0x18))
#define TIM2_CCER  (*(volatile uint32_t*)(TIM2_BASE + 0x20))
#define TIM2_CNT   (*(volatile uint32_t*)(TIM2_BASE + 0x24))
#define TIM2_PSC   (*(volatile uint32_t*)(TIM2_BASE + 0x28))
#define TIM2_ARR   (*(volatile uint32_t*)(TIM2_BASE + 0x2C))
#define TIM2_CCR1  (*(volatile uint32_t*)(TIM2_BASE + 0x34))
#define clk_4mhz        32000000
#define servo_prescaler 32
#define RCC_IOPENR  (*(volatile uint32_t*)0x4002102C)
#define RCC_APB1ENR (*(volatile uint32_t*)0x40021038)

#define MODE_ALT 2
#define OTYPE_PP 0
#define SPEED_LOW 0
#define PUPD_NONE 0



void GPIO_Init(uint32_t PORT, uint8_t PIN, uint8_t MODE,
               uint8_t OTYPE, uint8_t SPEED, uint8_t PUPD) {
    volatile uint32_t* moder = (volatile uint32_t*)(PORT + 0x00);
    *moder &= ~(3 << (PIN * 2));
    *moder |=  (MODE << (PIN * 2));

    volatile uint32_t* otyper = (volatile uint32_t*)(PORT + 0x04);
    *otyper &= ~(1 << PIN);
    *otyper |=  (OTYPE << PIN);

    volatile uint32_t* ospeedr = (volatile uint32_t*)(PORT + 0x08);
    *ospeedr &= ~(3 << (PIN * 2));
    *ospeedr |=  (SPEED << (PIN * 2));

    volatile uint32_t* pupdr = (volatile uint32_t*)(PORT + 0x0C);
    *pupdr &= ~(3 << (PIN * 2));
    *pupdr |=  (PUPD << (PIN * 2));
}

void selecalt_func(uint32_t PORT, uint32_t PIN, uint32_t alt_func) {
    alt_func &= 0xFU;
    if (PIN <= 7) {
        volatile uint32_t* AFR_L = (volatile uint32_t*)(PORT + 0x20);
        *AFR_L &= ~(0xFUL << (PIN * 4));
        *AFR_L |=  ((uint32_t)alt_func << (PIN * 4));
    } else {
        volatile uint32_t* AFR_H = (volatile uint32_t*)(PORT + 0x24);
        *AFR_H &= ~(0xFUL << ((PIN - 8) * 4));
        *AFR_H |=  ((uint32_t)alt_func << ((PIN - 8) * 4));
    }
}

static void delay_ms(uint32_t ms) {
    while (ms--) {
        for (uint32_t i = 0; i < 1000; i++) {
            asm volatile ("nop");
        }
    }
}

void Servo_motor_Init(uint32_t period_ms) {
    TIM2_CR1 |= (1 << 7);
    TIM2_CCMR1 |= (6 << 4);
    TIM2_CCER  |= (1 << 0);
    TIM2_CNT = 0;
    TIM2_PSC = servo_prescaler - 1;
    TIM2_ARR = (clk_4mhz * period_ms) / (servo_prescaler * 1000) - 1;
    TIM2_CCR1 = 0;
    TIM2_EGR |= (1 << 0);
    TIM2_CR1 |= (1 << 0);
}

void set_servo_angle(uint16_t period_ms, uint8_t angle) {
    uint32_t arr = TIM2_ARR;
    if (angle > 180) angle = 180;
    uint32_t p_us = 500 + (angle * 2000) / 180;
    TIM2_CCR1 = (p_us * (arr + 1)) / (period_ms * 1000);
}

void setup() {
    RCC_IOPENR  |= (1 << 0);
    RCC_APB1ENR |= (1 << 0);

    GPIO_Init(GPIOA, 0, MODE_ALT, OTYPE_PP, SPEED_LOW, PUPD_NONE);
    selecalt_func(GPIOA, 0, 2);
Servo_motor_Init(20);


}

void loop() {

    set_servo_angle(20, 0);    delay_ms(2000);   // 2 ثانية
    set_servo_angle(20, 45);   delay_ms(2000);
    set_servo_angle(20, 90);   delay_ms(2000);
    set_servo_angle(20, 135);  delay_ms(2000);
    set_servo_angle(20, 180);  delay_ms(2000);

 
}
