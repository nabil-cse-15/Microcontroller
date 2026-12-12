
#define PERIPHERAL_BASE       0x40000000
#define PERIPHERAL_ALIAS_BASE 0x42000000

#define RCC_BASE   0x40021000
#define GPIOC_BASE 0x40011000

#define RCC_APB2ENR_ADDR (RCC_BASE + 0x18)
#define GPIOC_ODR_ADDR   (GPIOC_BASE + 0x0C)

#define GPIOC_CRH (*(volatile unsigned int *)(GPIOC_BASE + 0x04))

#define BIT_BAND(reg_addr, bit) \
(*(volatile unsigned int *)(PERIPHERAL_ALIAS_BASE + ((reg_addr - PERIPHERAL_BASE) * 32) + (bit * 4)))

#define PORTC_CLOCK_ENABLE BIT_BAND(RCC_APB2ENR_ADDR, 4)
#define PC13_OUTPUT BIT_BAND(GPIOC_ODR_ADDR, 13)

int main(void)
{
    // Enable GPIOC Clock
    PORTC_CLOCK_ENABLE = 1;

    // Configure PC13 as Output Push-Pull, 2MHz
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (0x2 << 20);

    while(1)
    {
        PC13_OUTPUT = 1;  // LED ON

        for(volatile int i = 0; i < 1000000; i++);

        PC13_OUTPUT = 1;  // LED OFF

        for(volatile int i = 0; i < 1000000; i++);
    }

    return 0;
}
