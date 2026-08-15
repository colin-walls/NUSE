/*************************************************************************
*
*   This file contains the definition of data types used by Nucleus SE
*   These are intended to aid portability and ned to be reviewed/adjusted
*   for a change in CPU and/or compiler
*   Some CPU-specific information is also maintained here:
*       Critical section entry/exit macros
*       Context saving data
*       Native interrupt support macros
*       Managed interrupt support macros
*
*************************************************************************/

/* Check to see if the file has been included already.  */
#ifndef _NUSE_TYPES_H_
#define _NUSE_TYPES_H_


/* Data types used by Nucleus SE - these may need to be adjusted for different compilers/CPUs */

typedef unsigned char U8;       /* unsigned 8 bit integer */
typedef signed char S8;         /* signed 8 bit integer */
typedef unsigned short U16;     /* unsigned 16 bit integer */
typedef unsigned long U32;      /* unsigned 32 bit integer */
typedef void * ADDR;            /* pointer/address */

typedef S8 STATUS;              /* service call status return value */
typedef U8 OPTION;              /* service call option parameter value */

typedef U8 NUSE_TASK;           /* kernel object index data types */
typedef U8 NUSE_PARTITION_POOL;
typedef U8 NUSE_MAILBOX;
typedef U8 NUSE_QUEUE;
typedef U8 NUSE_PIPE;
typedef U8 NUSE_SEMAPHORE;
typedef U8 NUSE_EVENT_GROUP;
typedef U8 NUSE_TIMER;

#define TRUE (1)
#define FALSE (0)

#define NULL (0)

#define LONIB(x) ((x) & 0xf)
#define HINIB(x) (((x) >> 4) & 0xf)
#define NUSE_STRINGIFY_VALUE(x) #x
#define NUSE_STRINGIFY(x) NUSE_STRINGIFY_VALUE(x)

#define ROM
#define RAM

typedef void (*PF0)(void);
typedef void (*PF1)(U8);
typedef void (*PF2)(U8, ADDR);

/*** CPU specfics ***/

#define NUSE_TARGET_COLDFIRE    1
#define NUSE_TARGET_AVR         2

#ifndef NUSE_TARGET
    #if defined(__AVR__)
        #define NUSE_TARGET NUSE_TARGET_AVR
    #else
        #define NUSE_TARGET NUSE_TARGET_COLDFIRE
    #endif
#endif

#if NUSE_TARGET == NUSE_TARGET_AVR

    #define INTERRUPT __attribute__((signal, used))

    #define NUSE_CS_Enter()                         \
        do                                          \
        {                                           \
            if (NUSE_Task_State == NUSE_TASK_CONTEXT) \
            {                                       \
                __asm__ __volatile__("cli" ::: "memory"); \
            }                                       \
        } while (0)

    #define NUSE_CS_Exit()                          \
        do                                          \
        {                                           \
            if (NUSE_Task_State == NUSE_TASK_CONTEXT) \
            {                                       \
                __asm__ __volatile__("sei" ::: "memory"); \
            }                                       \
        } while (0)

    #define NUSE_REGISTERS          2

    #ifndef NUSE_AVR_INITIAL_SREG
        #define NUSE_AVR_INITIAL_SREG   0x80
    #endif

    #define NUSE_CONTEXT_SWAP() NUSE_Context_Swap()

    #define NUSE_REAL_TIME_CLOCK_VECTOR __vector_14

    void NUSE_Context_Swap(void);
    void NUSE_AVR_Initialize_Context(NUSE_TASK task);
    void NUSE_AVR_Port_Initialize(void);
    void NUSE_AVR_UART_Put_Char(char ch);
    void NUSE_AVR_UART_Put_String(const char *string);
    int puts(const char *string);

    #ifndef NUSE_PORT_INITIALIZE
        #define NUSE_PORT_INITIALIZE() NUSE_AVR_Port_Initialize()
    #endif

    /* Interrupt Service Routine Support */

    #define NUSE_NISR_Enter() \
    static U8 NUSE_Old_Task_State; \
    NUSE_Old_Task_State = NUSE_Task_State; \
    NUSE_Task_State = NUSE_NISR_CONTEXT;

    #define NUSE_NISR_Exit() \
    NUSE_Task_State = NUSE_Old_Task_State;

    #define NUSE_AVR_CONTEXT_SAVE_ASM \
        "push r0\n\t" \
        "in r0, __SREG__\n\t" \
        "cli\n\t" \
        "push r0\n\t" \
        "push r1\n\t" \
        "clr r1\n\t" \
        "push r2\n\t" \
        "push r3\n\t" \
        "push r4\n\t" \
        "push r5\n\t" \
        "push r6\n\t" \
        "push r7\n\t" \
        "push r8\n\t" \
        "push r9\n\t" \
        "push r10\n\t" \
        "push r11\n\t" \
        "push r12\n\t" \
        "push r13\n\t" \
        "push r14\n\t" \
        "push r15\n\t" \
        "push r16\n\t" \
        "push r17\n\t" \
        "push r18\n\t" \
        "push r19\n\t" \
        "push r20\n\t" \
        "push r21\n\t" \
        "push r22\n\t" \
        "push r23\n\t" \
        "push r24\n\t" \
        "push r25\n\t" \
        "push r26\n\t" \
        "push r27\n\t" \
        "push r28\n\t" \
        "push r29\n\t" \
        "push r30\n\t" \
        "push r31\n\t" \
        "lds r26, NUSE_Task_Active\n\t" \
        "lsl r26\n\t" \
        "lsl r26\n\t" \
        "ldi r30, lo8(NUSE_Task_Context)\n\t" \
        "ldi r31, hi8(NUSE_Task_Context)\n\t" \
        "add r30, r26\n\t" \
        "adc r31, r1\n\t" \
        "in r0, __SP_L__\n\t" \
        "st Z+, r0\n\t" \
        "in r0, __SP_H__\n\t" \
        "st Z+, r0\n\t" \
        "st Z+, r1\n\t" \
        "st Z, r1\n\t"

    #define NUSE_AVR_CONTEXT_RESTORE_ASM \
        "lds r26, NUSE_Task_Next\n\t" \
        "sts NUSE_Task_Active, r26\n\t" \
        "lsl r26\n\t" \
        "lsl r26\n\t" \
        "ldi r30, lo8(NUSE_Task_Context)\n\t" \
        "ldi r31, hi8(NUSE_Task_Context)\n\t" \
        "add r30, r26\n\t" \
        "adc r31, r1\n\t" \
        "ld r28, Z+\n\t" \
        "ld r29, Z+\n\t" \
        "ld r0, Z+\n\t" \
        "ld r31, Z\n\t" \
        "mov r30, r0\n\t" \
        "out __SP_H__, r29\n\t" \
        "out __SP_L__, r28\n\t" \
        "or r0, r31\n\t" \
        "breq 1f\n\t" \
        "ldi r24, " NUSE_STRINGIFY(NUSE_AVR_INITIAL_SREG) "\n\t" \
        "out __SREG__, r24\n\t" \
        "ijmp\n\t" \
        "1:\n\t" \
        "pop r31\n\t" \
        "pop r30\n\t" \
        "pop r29\n\t" \
        "pop r28\n\t" \
        "pop r27\n\t" \
        "pop r26\n\t" \
        "pop r25\n\t" \
        "pop r24\n\t" \
        "pop r23\n\t" \
        "pop r22\n\t" \
        "pop r21\n\t" \
        "pop r20\n\t" \
        "pop r19\n\t" \
        "pop r18\n\t" \
        "pop r17\n\t" \
        "pop r16\n\t" \
        "pop r15\n\t" \
        "pop r14\n\t" \
        "pop r13\n\t" \
        "pop r12\n\t" \
        "pop r11\n\t" \
        "pop r10\n\t" \
        "pop r9\n\t" \
        "pop r8\n\t" \
        "pop r7\n\t" \
        "pop r6\n\t" \
        "pop r5\n\t" \
        "pop r4\n\t" \
        "pop r3\n\t" \
        "pop r2\n\t" \
        "pop r1\n\t" \
        "pop r0\n\t" \
        "out __SREG__, r0\n\t" \
        "pop r0\n\t" \
        "ret\n\t"

    #define NUSE_MANAGED_ISR(isrname, isrcode) \
    void isrname(void) __attribute__((signal, naked, used)); \
    void isrname(void) \
    { \
        __asm__ __volatile__( \
            NUSE_AVR_CONTEXT_SAVE_ASM \
            "lds r24, NUSE_Task_State\n\t" \
            "sts NUSE_Task_Saved_State, r24\n\t" \
            "ldi r24, " NUSE_STRINGIFY(NUSE_MISR_CONTEXT) "\n\t" \
            "sts NUSE_Task_State, r24\n\t" \
            "call " #isrcode "\n\t" \
            "lds r24, NUSE_Task_Saved_State\n\t" \
            "sts NUSE_Task_State, r24\n\t" \
            NUSE_AVR_CONTEXT_RESTORE_ASM); \
    }

#else

    #define INTERRUPT

    /* Critical section delimiters */

    #define NUSE_CS_Enter()                 \
        if (NUSE_Task_State == NUSE_TASK_CONTEXT)   \
            asm(" move.w #$2700,sr");

    #define NUSE_CS_Exit()                  \
        if (NUSE_Task_State == NUSE_TASK_CONTEXT)   \
            asm(" move.w #$2000,sr");

    #define NUSE_REGISTERS          18
    #define NUSE_STATUS_REGISTER    ((ADDR)0x40002000)

    #define NUSE_CONTEXT_SWAP() \
        asm(" trap #0");

    #define NUSE_REAL_TIME_CLOCK_VECTOR NUSE_Real_Time_Clock_ISR

    #ifndef NUSE_PORT_INITIALIZE
        #define NUSE_PORT_INITIALIZE() ((void)0)
    #endif

    /* Interrupt Service Routine Support */

    /* Native interrupts */

    #define NUSE_NISR_Enter() \
    static U8 NUSE_Old_Task_State; \
    NUSE_Old_Task_State = NUSE_Task_State; \
    NUSE_Task_State = NUSE_NISR_CONTEXT;

    #define NUSE_NISR_Exit() \
    NUSE_Task_State = NUSE_Old_Task_State;

    /* Managed interrupts */

    #define NUSE_MANAGED_ISR(isrname, isrcode) \
    void isrname () \
    { \
    asm(" XREF _NUSE_Task_Active"); \
    asm(" XREF _NUSE_Task_Next"); \
    asm(" XREF _NUSE_Task_Context"); \
    asm(" move.l d0,-(sp)"); \
    asm(" move.l a0,-(sp)"); \
    asm(" lea _NUSE_Task_Context,a0"); \
    asm(" clr d0"); \
    asm(" move.b _NUSE_Task_Active,d0"); \
    asm(" lsl #3,d0"); \
    asm(" add.l d0,a0"); \
    asm(" lsl #3,d0"); \
    asm(" add.l d0,a0"); \
    asm(" move.l (sp)+,(a0)+"); \
    asm(" move.l (sp)+,(a0)+"); \
    asm(" movem.l d1-d7/a1-a6,(a0)"); \
    asm(" lea.l 52(a0),a0"); \
    asm(" move.l (sp)+,(a0)+"); \
    asm(" move.l (sp)+,(a0)+"); \
    asm(" move.l sp,(a0)"); \
    NUSE_Task_Saved_State = NUSE_Task_State; \
    NUSE_Task_State = NUSE_MISR_CONTEXT; \
    isrcode(); \
    NUSE_Task_State = NUSE_Task_Saved_State; \
    asm(" lea _NUSE_Task_Context,a0"); \
    asm(" clr d0"); \
    asm(" move.b _NUSE_Task_Next,d0"); \
    asm(" move.b d0,_NUSE_Task_Active"); \
    asm(" addq #1,d0"); \
    asm(" lsl #3,d0"); \
    asm(" add.l d0,a0"); \
    asm(" lsl #3,d0"); \
    asm(" add.l d0,a0"); \
    asm(" move.l -(a0),sp"); \
    asm(" move.l -(a0),-(sp)"); \
    asm(" move.l -(a0),-(sp)"); \
    asm(" lea.l -52(a0),a0"); \
    asm(" movem.l (a0),d1-d7/a1-a6"); \
    asm(" move.l -(a0),d0"); \
    asm(" move.l -(a0),a0"); \
    asm(" rte"); \
    }

#endif

#endif  /* ! _NUSE_TYPES_H_ */
