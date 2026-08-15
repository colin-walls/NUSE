#include "nuse_types.h"
#include "nuse_config.h"
#include "nuse_config_check.h"
#include "nuse_codes.h"

void task0(void);
void task1(void);
void task2(void);

ROM ADDR NUSE_Task_Start_Address[NUSE_TASK_NUMBER] =
{
    (ADDR)task0,
    (ADDR)task1,
    (ADDR)task2
};

#if NUSE_SCHEDULER_TYPE != NUSE_RUN_TO_COMPLETION_SCHEDULER

ADDR stack0[128];
ADDR stack1[128];
ADDR stack2[128];

ROM ADDR NUSE_Task_Stack_Base[NUSE_TASK_NUMBER] =
{
    stack0,
    stack1,
    stack2
};

ROM U16 NUSE_Task_Stack_Size[NUSE_TASK_NUMBER] =
{
    128,
    128,
    128
};

#endif
