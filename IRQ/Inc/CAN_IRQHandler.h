#ifndef CAN_IRQHANDLER_H
#define CAN_IRQHANDLER_H

#include "EXTI_IRQHandler.h"
#include "main.h"
#include "can.h"

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);

#endif