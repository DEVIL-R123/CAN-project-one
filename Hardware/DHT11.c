#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void DHT_Init_OUT(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructer;
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_Out_OD;
	GPIO_InitStructer.GPIO_Pin=GPIO_Pin_14;
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructer);
}

void DHT_Init_IN(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructer;
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	GPIO_InitStructer.GPIO_Pin=GPIO_Pin_14;
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructer);
}
/*总线为低电平，说明DHT11发送响应信号，先将总线拉低至少18ms，再把总线拉高20-40ms*/
void DHT_Start(void)
{
	DHT_Init_OUT();
	GPIO_ResetBits(GPIOB,GPIO_Pin_14);
	Delay_ms(20);
	GPIO_SetBits(GPIOB,GPIO_Pin_14);
	Delay_us(30);
}

uint8_t DHT_Check(void)
{
	DHT_Init_IN();
	uint8_t retry=0;
	/*判断总线是否拉低80us DHT响应信号*/
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14) && retry<100)
	{
		retry++;
		Delay_us(1);
	}
	if(retry>100) return 1; //超时退出
	retry=0;
	/*等待DHT拉高80us*/
	while(!GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14) && retry<100)
	{
		retry++;
		Delay_us(1);
	}
	return (retry>100)? 1:0; //判断超时退出
}

uint8_t DHT_ReadBits(void)
{
	uint8_t retry=0;
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14)&& retry<100)
	{
		retry++;
		Delay_us(1);
	}
	retry=0;
	while(!GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14)&& retry<100)
	{
		retry++;
		Delay_us(1);
	}
	Delay_us(40); 
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14)) return 1;
	return 0;
}

uint8_t DHT_ReadByte(void)
{
	uint8_t Data=0;
	for(uint8_t i=0;i<8;i++)
	{
		Data<<=1;
		Data|=DHT_ReadBits();
	}
	return Data;
}

uint8_t DHT_ReadData(uint8_t *humi, uint8_t *temp)
{
	uint8_t Buf[5]={0};
	DHT_Start();
	if(DHT_Check()!=0) return 1; //检测为1 退出，为0执行
	
	for(uint8_t i=0;i<5;i++)
	{
		Buf[i]=DHT_ReadByte();
	}
	if((Buf[0]+Buf[1]+Buf[2]+Buf[3])!=Buf[4])
	{
		return 2;
	}
	*humi=Buf[0];
	*temp=Buf[2];
	return 0;
}

uint8_t DHT_Init(void)
{
	DHT_Init_OUT();
	GPIO_SetBits(GPIOB,GPIO_Pin_14);
	DHT_Start();
	return DHT_Check();
}

