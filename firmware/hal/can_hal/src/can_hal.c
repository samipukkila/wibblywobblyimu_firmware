#include "can_hal.h"

#include "can.h"
#include "stm32f1xx_hal_can.h"

static CanHal_RxCallbackFunction_t s_rx_callback = NULL;

static void (*tx_callback_mailbox0)(void) = NULL;
static void (*tx_callback_mailbox1)(void) = NULL;
static void (*tx_callback_mailbox2)(void) = NULL;

uint8_t CanHal_Init(void) {
  CAN_FilterTypeDef sFilterConfig;

  sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
  sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
  sFilterConfig.FilterIdHigh = 0x0000;
  sFilterConfig.FilterIdLow = 0x0000;
  sFilterConfig.FilterMaskIdHigh = 0x0000;
  sFilterConfig.FilterMaskIdLow = 0x0000;
  sFilterConfig.FilterFIFOAssignment = 0;
  sFilterConfig.FilterActivation = ENABLE;
  sFilterConfig.FilterBank = 12;

  if (HAL_CAN_ConfigFilter(&hcan, &sFilterConfig) != HAL_OK) {
    return 1;
  }

  if (HAL_CAN_Start(&hcan) != HAL_OK) {
    return 1;
  }

  if (HAL_CAN_ActivateNotification(
          &hcan, CAN_IT_TX_MAILBOX_EMPTY | CAN_IT_RX_FIFO0_MSG_PENDING |
                     CAN_IT_LAST_ERROR_CODE | CAN_IT_ERROR) != HAL_OK) {
    return 1;
  }

  return 0;
}

void CanHal_SetRxCallback(CanHal_RxCallbackFunction_t callback) {
  s_rx_callback = callback;
}

void __attribute__((used)) HAL_CAN_RxFifo0MsgPendingCallback(
    CAN_HandleTypeDef *hcan) {
  CAN_RxHeaderTypeDef rxHeader;
  uint8_t rxData[8];

  if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rxHeader, rxData) != HAL_OK) {
    return;
  }

  if (s_rx_callback != NULL) {
    s_rx_callback(rxHeader.StdId, rxHeader.DLC, rxData);
  }
}

uint8_t CanHal_Send(uint32_t msg_id, uint32_t msg_len,
                    const uint8_t *const msg_data,
                    void (*sent_callback)(void)) {
  uint32_t mailbox;

  if (msg_len > 8) {
    return 1;
  }

  const CAN_TxHeaderTypeDef header = {.StdId = msg_id,
                                      .ExtId = 0,
                                      .IDE = CAN_ID_STD,
                                      .RTR = CAN_RTR_DATA,
                                      .DLC = msg_len,
                                      .TransmitGlobalTime = DISABLE};

  HAL_StatusTypeDef retval =
      HAL_CAN_AddTxMessage(&hcan, &header, msg_data, &mailbox);

  if (CAN_TX_MAILBOX0 == mailbox) {
    tx_callback_mailbox0 = sent_callback;
  } else if (CAN_TX_MAILBOX1 == mailbox) {
    tx_callback_mailbox1 = sent_callback;
  } else if (CAN_TX_MAILBOX2 == mailbox) {
    tx_callback_mailbox2 = sent_callback;
  }

  return (retval == HAL_OK) ? 0 : 1;
}

void __attribute__((used)) HAL_CAN_TxMailbox0CompleteCallback(
    CAN_HandleTypeDef *hcan) {
  (void)hcan;
  if (tx_callback_mailbox0 != NULL) {
    tx_callback_mailbox0();
    tx_callback_mailbox0 = NULL;
  }
}

void __attribute__((used)) HAL_CAN_TxMailbox1CompleteCallback(
    CAN_HandleTypeDef *hcan) {
  (void)hcan;
  if (tx_callback_mailbox1 != NULL) {
    tx_callback_mailbox1();
    tx_callback_mailbox1 = NULL;
  }
}

void __attribute__((used)) HAL_CAN_TxMailbox2CompleteCallback(
    CAN_HandleTypeDef *hcan) {
  (void)hcan;
  if (tx_callback_mailbox2 != NULL) {
    tx_callback_mailbox2();
    tx_callback_mailbox2 = NULL;
  }
}

bool CanHal_BusIsHealthy(void) {
  return (hcan.ErrorCode == HAL_CAN_ERROR_NONE);
}