#include "stm32f10x.h"                  // Device header

uint16_t BLUE_RxFlag;
uint16_t BLUE_RxData;

void Blue_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructre;
	/*TX*/
	GPIO_InitStructre.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStructre.GPIO_Pin=GPIO_Pin_10;
	GPIO_InitStructre.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructre);
	/*RX*/
	GPIO_InitStructre.GPIO_Mode=GPIO_Mode_IPD;
	GPIO_InitStructre.GPIO_Pin=GPIO_Pin_11;
	GPIO_InitStructre.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructre);
	
	USART_InitTypeDef USART_InitStructer;
	USART_InitStructer.USART_BaudRate=9600;
	USART_InitStructer.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	USART_InitStructer.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;
	USART_InitStructer.USART_Parity=USART_Parity_No;
	USART_InitStructer.USART_StopBits=USART_StopBits_1;
	USART_InitStructer.USART_WordLength=USART_WordLength_8b;
	USART_Init(USART3,&USART_InitStructer);
	
	USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructer;
	NVIC_InitStructer.NVIC_IRQChannel=USART3_IRQn;
	NVIC_InitStructer.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStructer.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStructer.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&NVIC_InitStructer);
	
	USART_Cmd(USART3,ENABLE);
}

void Blue_SendByte(uint8_t Byte)
{
	USART_SendData(USART3,Byte);
	while(USART_GetFlagStatus(USART3,USART_FLAG_TXE)==RESET);
}


uint8_t Blue_GetFlag(void)
{
	if(BLUE_RxFlag==1)
	{
		BLUE_RxFlag=0;
		return 1;
	}
	return 0;
}

uint8_t Blue_GetData(void)
{
	return BLUE_RxData;
}

void USART3_IRQHandler(void)
{
	if(USART_GetFlagStatus(USART3,USART_FLAG_RXNE)==SET)
	{
		BLUE_RxFlag=1;
		BLUE_RxData=USART_ReceiveData(USART3);
		USART_ClearITPendingBit(USART3,USART_FLAG_RXNE);
	}
}
