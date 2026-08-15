#include "nuse.h"

#if NUSE_TARGET == NUSE_TARGET_AVR

#ifndef F_CPU
    #define F_CPU 16000000UL
#endif

#ifndef NUSE_AVR_ENABLE_UART
    #define NUSE_AVR_ENABLE_UART FALSE
#endif

#ifndef NUSE_AVR_UART_POLL_UDRE
    #define NUSE_AVR_UART_POLL_UDRE TRUE
#endif

#ifndef NUSE_AVR_ENABLE_TIMER0_TICK
    #define NUSE_AVR_ENABLE_TIMER0_TICK TRUE
#endif

#define NUSE_AVR_REG8(address) (*(volatile U8 *)(address))

#define NUSE_AVR_UCSR0A    NUSE_AVR_REG8(0xc0)
#define NUSE_AVR_UCSR0B    NUSE_AVR_REG8(0xc1)
#define NUSE_AVR_UCSR0C    NUSE_AVR_REG8(0xc2)
#define NUSE_AVR_UBRR0L    NUSE_AVR_REG8(0xc4)
#define NUSE_AVR_UBRR0H    NUSE_AVR_REG8(0xc5)
#define NUSE_AVR_UDR0      NUSE_AVR_REG8(0xc6)

#define NUSE_AVR_TCCR0A    NUSE_AVR_REG8(0x44)
#define NUSE_AVR_TCCR0B    NUSE_AVR_REG8(0x45)
#define NUSE_AVR_TCNT0     NUSE_AVR_REG8(0x46)
#define NUSE_AVR_OCR0A     NUSE_AVR_REG8(0x47)
#define NUSE_AVR_TIMSK0    NUSE_AVR_REG8(0x6e)

#define NUSE_AVR_U2X0      1
#define NUSE_AVR_UDRE0     5
#define NUSE_AVR_TXEN0     3
#define NUSE_AVR_UCSZ00    1
#define NUSE_AVR_UCSZ01    2

#define NUSE_AVR_WGM01     1
#define NUSE_AVR_CS00      0
#define NUSE_AVR_CS01      1
#define NUSE_AVR_OCIE0A    1

#if (NUSE_SCHEDULER_TYPE == NUSE_TIME_SLICE_SCHEDULER) || \
    (NUSE_TIMER_NUMBER != 0) || NUSE_TASK_SLEEP || \
    NUSE_SYSTEM_TIME_SUPPORT || NUSE_INCLUDE_EVERYTHING
    #define NUSE_AVR_TICK_REQUIRED TRUE
#else
    #define NUSE_AVR_TICK_REQUIRED FALSE
#endif

static void NUSE_AVR_UART_Initialize(void)
{
#if NUSE_AVR_ENABLE_UART
    U16 ubrr;

    ubrr = (U16)((F_CPU / (8UL * 115200UL)) - 1UL);
    NUSE_AVR_UCSR0A = (U8)(1 << NUSE_AVR_U2X0);
    NUSE_AVR_UBRR0H = (U8)(ubrr >> 8);
    NUSE_AVR_UBRR0L = (U8)ubrr;
    NUSE_AVR_UCSR0B = (U8)(1 << NUSE_AVR_TXEN0);
    NUSE_AVR_UCSR0C =
        (U8)((1 << NUSE_AVR_UCSZ01) | (1 << NUSE_AVR_UCSZ00));
#endif
}

static void NUSE_AVR_Timer0_Initialize(void)
{
#if NUSE_AVR_TICK_REQUIRED && NUSE_AVR_ENABLE_TIMER0_TICK
    NUSE_AVR_TCCR0A = (U8)(1 << NUSE_AVR_WGM01);
    NUSE_AVR_TCCR0B = 0;
    NUSE_AVR_TCNT0 = 0;
    NUSE_AVR_OCR0A = (U8)((F_CPU / (64UL * 1000UL)) - 1UL);
    NUSE_AVR_TIMSK0 |= (U8)(1 << NUSE_AVR_OCIE0A);
    NUSE_AVR_TCCR0B = (U8)((1 << NUSE_AVR_CS01) | (1 << NUSE_AVR_CS00));
#endif
}

void NUSE_AVR_Port_Initialize(void)
{
    NUSE_AVR_UART_Initialize();
    NUSE_AVR_Timer0_Initialize();
#if NUSE_AVR_TICK_REQUIRED && NUSE_AVR_ENABLE_TIMER0_TICK && \
    (NUSE_SCHEDULER_TYPE == NUSE_RUN_TO_COMPLETION_SCHEDULER)
    __asm__ __volatile__("sei" ::: "memory");
#endif
}

void NUSE_AVR_UART_Put_Char(char ch)
{
#if NUSE_AVR_ENABLE_UART
    #if NUSE_AVR_UART_POLL_UDRE
    while ((NUSE_AVR_UCSR0A & (U8)(1 << NUSE_AVR_UDRE0)) == 0)
    {
    }
    #endif
    NUSE_AVR_UDR0 = (U8)ch;
#else
    (void)ch;
#endif
}

void NUSE_AVR_UART_Put_String(const char *string)
{
    while (*string != '\0')
    {
        NUSE_AVR_UART_Put_Char(*string++);
    }
}

int puts(const char *string)
{
    NUSE_AVR_UART_Put_String(string);
    NUSE_AVR_UART_Put_String("\r\n");
    return 0;
}

#endif
