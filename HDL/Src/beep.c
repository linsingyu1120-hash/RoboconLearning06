#include "beep.h"
#include "CAN_IRQHandler.h"

typedef enum
{
    BEEP_STATE_IDLE = 0U,
    BEEP_STATE_ON,
    BEEP_STATE_OFF,
    BEEP_STATE_REPLY
} BeepState_t;

static volatile BeepState_t beep_state = BEEP_STATE_IDLE;
static volatile uint8_t beep_count = 0U;
static volatile uint32_t start_ms = 0U;

void Beep_Init(void)
{
    // todo
    BEEP_ON();
    HAL_Delay(200);
    BEEP_OFF();
    HAL_Delay(200);

    BEEP_ON();
    HAL_Delay(50);
    BEEP_OFF();
    HAL_Delay(50);

    BEEP_ON();
    HAL_Delay(50);
    BEEP_OFF();
    HAL_Delay(50);
}

void Beep_Alarm(uint8_t times)
{
    uint8_t i;

    for (i = 0; i < times; i++)
    {
        // todo
        BEEP_ON();
        HAL_Delay(40);
        BEEP_OFF();
        HAL_Delay(40);
    }
}

void Beep_Start(uint8_t times)
{
    BEEP_OFF();
    beep_count = times;
    start_ms = HAL_GetTick();

    if (beep_count == 0U)
    {
        beep_state = BEEP_STATE_REPLY;
    }
    else
    {
        BEEP_ON();
        beep_state = BEEP_STATE_ON;
    }
}

void mode_beep(void)
{
    uint32_t now_ms = HAL_GetTick();
    uint8_t TxData[8] = {'O', 'K'};

    switch (beep_state)
    {
    case BEEP_STATE_IDLE:
        break;

    case BEEP_STATE_ON:
        if ((uint32_t)(now_ms - start_ms) >= 50U)
        {
            BEEP_OFF();
            beep_count--;
            start_ms = now_ms;

            if (beep_count == 0U)
            {
                beep_state = BEEP_STATE_REPLY;
            }
            else
            {
                beep_state = BEEP_STATE_OFF;
            }
        }
        break;

    case BEEP_STATE_OFF:
        if ((uint32_t)(now_ms - start_ms) >= 50U)
        {
            BEEP_ON();
            start_ms = now_ms;
            beep_state = BEEP_STATE_ON;
        }
        break;

    case BEEP_STATE_REPLY:
        CAN_Send_Message(0x02010101U, 2U, TxData);
        beep_state = BEEP_STATE_IDLE;
        break;

    default:
        BEEP_OFF();
        beep_count = 0U;
        beep_state = BEEP_STATE_IDLE;
        break;
    }
}