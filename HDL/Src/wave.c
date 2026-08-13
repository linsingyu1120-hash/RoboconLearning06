#include "wave.h"
#include "usart.h"
#include <math.h>
#include <string.h>

#define PI 3.1415926f

void Sine_Wave(void)
{
    static float theta = 0.0f;

    const float theta_addition = 2.0f * PI / 100.0f;
    float y;
    static uint8_t tx_buffer[8];

    y = sinf(theta);
    memcpy(tx_buffer, &y, sizeof(y));
    tx_buffer[4] = 0x00;
    tx_buffer[5] = 0x00;
    tx_buffer[6] = 0x80;
    tx_buffer[7] = 0x7F;

    if (HAL_UART_Transmit_IT(&huart1, tx_buffer, sizeof(tx_buffer)) != HAL_OK)
    {
        return;
    }

    theta += theta_addition;

    if (theta >= 2.0f * PI)
    {
        theta -= 2.0f * PI;
    }
}
