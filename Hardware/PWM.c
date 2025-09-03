#include "stm32f10x.h"                  // Device header


/*配置PWM PA1连接Montor PB0连接Servo*/
void PWM_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	/*Servo*/
	GPIO_InitTypeDef GPIO_InitStructer;
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStructer.GPIO_Pin=GPIO_Pin_0;
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructer);
	/*Montor*/
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStructer.GPIO_Pin=GPIO_Pin_1;
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructer);
	
	TIM_InternalClockConfig(TIM2);
	TIM_InternalClockConfig(TIM3);
	
	/*Servo*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructer;
	TIM_TimeBaseInitStructer.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitStructer.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStructer.TIM_Period=20000-1;
	TIM_TimeBaseInitStructer.TIM_Prescaler=72-1;
	TIM_TimeBaseInitStructer.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructer);
	/*Montor*/
	TIM_TimeBaseInitStructer.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitStructer.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStructer.TIM_Period=100-1;
	TIM_TimeBaseInitStructer.TIM_Prescaler=36-1;
	TIM_TimeBaseInitStructer.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructer);
	
	TIM_OCInitTypeDef TIM_OCInitStructer;
	TIM_OCStructInit(&TIM_OCInitStructer);
	TIM_OCInitStructer.TIM_OCMode=TIM_OCMode_PWM1;
	TIM_OCInitStructer.TIM_OCNPolarity=TIM_OCPolarity_High;
	TIM_OCInitStructer.TIM_OutputState=TIM_OutputState_Enable;
	TIM_OCInitStructer.TIM_Pulse=0;
	
	/*Montor*/
	TIM_OC2Init(TIM2,&TIM_OCInitStructer);
	/*Servo*/
	TIM_OC3Init(TIM3,&TIM_OCInitStructer);
	
	TIM_Cmd(TIM2,ENABLE);
	TIM_Cmd(TIM3,ENABLE);
}
/*Montor*/
void PWM_SetCompare2(uint16_t Compare)
{
	 TIM_SetCompare2(TIM2,Compare);
}
/*Servo*/
void PWM_SetCompare3(uint16_t Compare)
{
	TIM_SetCompare3(TIM3,Compare);
}
