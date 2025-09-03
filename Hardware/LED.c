#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructer;
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_Out_OD;
	GPIO_InitStructer.GPIO_Pin=GPIO_Pin_1;
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA,&GPIO_InitStructer);
}


void LED_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_1);
}

void LED_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_1);
}

void LED_Trigger(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_1);
	Delay_ms(10);
	GPIO_SetBits(GPIOA,GPIO_Pin_1);
}
