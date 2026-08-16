#include "CAN_IRQHandler.h"
#include "beep.h"
#include "water.h"

CAN_RxHeaderTypeDef RxHeader;
CAN_TxHeaderTypeDef TxHeader;
uint8_t RxData[8];
uint8_t TxData[8];
uint32_t TxMailbox;

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if (hcan->Instance != CAN1)
    {
        return;
    }

    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData) != HAL_OK)
    {
        return;
    }

    if ((RxHeader.ExtId == 0x01020101U) && (RxHeader.DLC == 1U))
    {
        Beep_Start(RxData[0]);
    }

    else if ((RxHeader.ExtId == 0x01020201U) && (RxHeader.DLC == 1U))
    {
        TxData[0] = 'O';
        TxData[1] = 'K';
        TxData[2] = Water_State_Setting(RxData[0]);
        CAN_Send_Message(0x02010201U, 3U, TxData);
    }
}

HAL_StatusTypeDef CAN_Send_Message(uint32_t ExtId, uint8_t DLC, uint8_t *TxData)
{

    TxHeader.ExtId = ExtId;
    TxHeader.IDE = CAN_ID_EXT;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = DLC;
    TxHeader.TransmitGlobalTime = DISABLE;

    return HAL_CAN_AddTxMessage(&hcan1, &TxHeader, TxData, &TxMailbox);
}
