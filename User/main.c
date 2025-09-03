#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "OLED_Data.h"
#include "Buzzer.h"
#include "LED.h"
#include "MyCAN.h"
#include "esp8266wifi.h"

/* 接受方           
每隔1ms定时接受数据，当发送方达到指定条件触发发送 接受方执行相应的行为
*/

CanTxMsg TrigMsg=
{
	.StdId=0x123,
	.ExtId=0x000000,
	.IDE=CAN_Id_Standard,
	.RTR=CAN_RTR_Data,
	.DLC=1,
	.Data={0x00}
};

uint8_t humi,temp,retry;
CanRxMsg RxMsg;
char ssid[] = "HONOR 70";
char password[] = "785855795";
char client_id[]="mqtt_c23b394b";
char server[]="t8f95e07.ala.dedicated.aliyun.emqxcloud.cn";
uint16_t port=8883;
char username[]="w-esp8266";
char topic1[]="humi";
char topic2[]="temp";
char topic3[]="control";

int main(void)
{
	LED_Init();
	USART_ESP8266_Init();
	ESP8266_ConnectWiFi(ssid,password);
	Delay_s(2);
	ESP8266_ConnectMQTT(server,port,client_id,username,password);
	Delay_s(3);
	OLED_Init();
	Buzzer_Init();
	//Montor_Init();
	MyCAN_Init();
	
	OLED_ShowString(0,0,"Humi:",OLED_8X16);
	OLED_ShowString(0,16,"Temp:",OLED_8X16);
	OLED_ShowString(0,32,"Count:",OLED_8X16);
	OLED_Update();
	while(1)
	{
		if(MyCAN_ReceiveFlag())
		{	
			MyCAN_Receive(&RxMsg);
			/*接受到定时发送的数据*/
			if(RxMsg.IDE==CAN_Id_Standard && RxMsg.StdId==0x111)
			{
				OLED_ShowNum(40,0,RxMsg.Data[0],3,OLED_8X16);
				OLED_ShowNum(40,16,RxMsg.Data[1],3,OLED_8X16);
				OLED_ShowNum(48,32,RxMsg.Data[2],3,OLED_8X16);
				OLED_Update();
				//向订阅的主题发送对应的数据
				ESP8266_PublishMQTT(topic1,RxMsg.Data[0]);
				ESP8266_PublishMQTT(topic2,RxMsg.Data[1]);
				LED_OFF();
				Buzzer_OFF();
			}
			/*接受到触发发送的数据*/
			if(RxMsg.IDE==CAN_Id_Standard && RxMsg.StdId==0x222)
			{		
				/*触发系统预警模式*/
				if(RxMsg.Data[0]==0x11)
				{
					LED_Trigger();
					Buzzer_ON();
				}
			}
			/*解释EMQX的数据向工厂发送*/
			if(ESP8266_RecieveMQTT(topic3)!=0){
				TrigMsg.Data[0]=ESP8266_RecieveMQTT(topic3);
				CAN_Transmit(CAN1,&TrigMsg);
			}
		}
	}
}


