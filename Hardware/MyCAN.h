#ifndef __MYCAN_H
#define __MYCAN_H

extern uint32_t CAN_TimFlag;

void MyCAN_Init(void);
void MyCAN_Transmit(CanTxMsg *CanMessage);
uint8_t MyCAN_ReceiveFlag(void);
void MyCAN_Receive(CanRxMsg *RxMessage);

#endif
