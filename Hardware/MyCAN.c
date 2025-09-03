#include "stm32f10x.h"                  // Device header
#include "TIM.h"

void MyCAN_Init(void)
{
   RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1,ENABLE);
   RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
   /*CAN_TX*/
	GPIO_InitTypeDef GPIO_InitStructer;
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStructer.GPIO_Pin=GPIO_Pin_12;
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructer);
	/*CAN_RX*/
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStructer.GPIO_Pin=GPIO_Pin_11;
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructer);
	
	/*配置CAN1总线*/
	CAN_InitTypeDef CAN_InitStructer;
	CAN_InitStructer.CAN_BS1=CAN_BS1_2tq;
	CAN_InitStructer.CAN_BS2=CAN_BS2_3tq;
	CAN_InitStructer.CAN_Mode=CAN_Mode_Normal;
	CAN_InitStructer.CAN_Prescaler=48;
	CAN_InitStructer.CAN_SJW=CAN_SJW_2tq;
	CAN_InitStructer.CAN_NART=DISABLE;
	CAN_InitStructer.CAN_ABOM=DISABLE;
	CAN_InitStructer.CAN_AWUM=DISABLE;
	CAN_InitStructer.CAN_RFLM=DISABLE;
	CAN_InitStructer.CAN_TTCM=DISABLE;
	CAN_InitStructer.CAN_TXFP=DISABLE;
	CAN_Init(CAN1,&CAN_InitStructer);
	
	/*配置CAN1滤波器*/
	CAN_FilterInitTypeDef CAN_FilterInitStructer;
	CAN_FilterInitStructer.CAN_FilterActivation=ENABLE;
	CAN_FilterInitStructer.CAN_FilterFIFOAssignment=CAN_Filter_FIFO0;
	CAN_FilterInitStructer.CAN_FilterIdHigh=0x0000;
	CAN_FilterInitStructer.CAN_FilterIdLow=0x0000;
	CAN_FilterInitStructer.CAN_FilterMaskIdHigh=0x0000;
	CAN_FilterInitStructer.CAN_FilterMaskIdLow=0x0000;
	CAN_FilterInitStructer.CAN_FilterMode=CAN_FilterMode_IdMask;
	CAN_FilterInitStructer.CAN_FilterNumber=0;//选择滤波器0
	CAN_FilterInitStructer.CAN_FilterScale=CAN_FilterScale_32bit;
	CAN_FilterInit(&CAN_FilterInitStructer);
}

void MyCAN_Transmit(CanTxMsg *CanMessage)
{
	/*选择发送邮箱*/
	uint8_t MyCanTransmitEmail=CAN_Transmit(CAN1,CanMessage);
	uint32_t TimeOut;
	/*判断发送标准位*/
	while(CAN_TransmitStatus(CAN1,MyCanTransmitEmail)!=CAN_TxStatus_Ok)
	{
		TimeOut++;
		//超时判断
		if(TimeOut>10000)
		{
			break;
		}
	}
}

/* 判断FIFO中是否有报文*/
uint8_t MyCAN_ReceiveFlag(void)
{
    if(CAN_MessagePending(CAN1,CAN_FIFO0)>0)
	{
		return 1;
	}
	return 0;
}
/*读取数据*/
void MyCAN_Receive(CanRxMsg *RxMessage)
{
	CAN_Receive(CAN1,CAN_FIFO0,RxMessage);//接受经过过滤器0的message
}

