#include "stm32f10x.h"                  // Device header


void Light_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructer;
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStructer.GPIO_Pin=GPIO_Pin_15;
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_InitStructer);
}

/*读出数组为1 表示暗*/
uint8_t Light_Value(void)
{
	return GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_15);
}
