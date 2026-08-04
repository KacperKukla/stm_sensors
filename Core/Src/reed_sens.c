#include "reed_sens.h"

#define REED_GPIO_PORT   GPIOA
#define REED_GPIO_PIN    GPIO_PIN_5

static ReedState_t r_state = REED_OPEN;

void ReedSens_Init(void)
{
    r_state = REED_OPEN;
}

void ReedSens_Update(void)
{

    if (HAL_GPIO_ReadPin(REED_GPIO_PORT, REED_GPIO_PIN) == GPIO_PIN_RESET)
    {
        r_state = REED_CLOSED;
    }
    else
    {
        r_state = REED_OPEN;
    }
}

ReedState_t ReedSens_GetState(void)
{
    return r_state;
}
