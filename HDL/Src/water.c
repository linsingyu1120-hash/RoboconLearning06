#include "water.h"

static volatile uint8_t water_state = 0;
static uint8_t water_init = 0;
static uint8_t water_step = 0;
static uint32_t start_ms = 0;

uint8_t Water_State_Setting(uint8_t state)
{
    if (state <= 1U)
    {
        water_state = state;
    }
    return water_state;
}

void mode_water(void)
{
    uint32_t now_ms = HAL_GetTick();

    if((water_state != 0) && (water_state != 1))
    {
        return;
    }

    if (water_state == 0U)
    {
        if (water_init != 0U)
        {
            LED_OFF(1);
            LED_OFF(2);
            LED_OFF(3);
            LED_OFF(4);

            water_init = 0U;
            water_step = 0U;
        }
        return;
    }

    if (water_init == 0U)
    {
        water_init = 1U;
        water_step = 0U;
        start_ms = now_ms;

        LED_ON(1);
        LED_OFF(2);
        LED_OFF(3);
        LED_OFF(4);

        return;
    }

    if ((uint32_t)(now_ms - start_ms) >= 200U)
    {
        start_ms = now_ms;

        switch (water_step)
        {
        case 0:
            LED_OFF(1);
            LED_ON(2);
            water_step = 1U;
            break;

        case 1:
            LED_OFF(2);
            LED_ON(3);
            water_step = 2U;
            break;

        case 2:
            LED_OFF(3);
            LED_ON(4);
            water_step = 3U;
            break;

        case 3:
            LED_OFF(4);
            LED_ON(1);
            water_step = 0U;
            break;

        default:
            water_step = 0U;
            break;
        }
    }
}