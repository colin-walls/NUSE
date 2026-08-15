#include "nuse.h"

static void demo_delay(void)
{
    volatile U16 count;

    for (count=0; count<25000; count++)
    {
        __asm__ __volatile__("nop");
    }
}

void task0(void)
{
    while (TRUE)
    {
        NUSE_AVR_UART_Put_Char('0');
        demo_delay();
        NUSE_Task_Relinquish();
    }
}

void task1(void)
{
    while (TRUE)
    {
        NUSE_AVR_UART_Put_Char('1');
        demo_delay();
        NUSE_Task_Relinquish();
    }
}

void task2(void)
{
    while (TRUE)
    {
        puts("2");
        demo_delay();
        NUSE_Task_Relinquish();
    }
}
