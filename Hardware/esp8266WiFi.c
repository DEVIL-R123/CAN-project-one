#include "stm32f10x.h"
#include "Delay.h"
#include "stdio.h"
#include <string.h>

#define recieve_size  256
uint8_t recieve_buf[recieve_size];
uint8_t recieve_index=0;


void USART_ESP8266_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);


    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);


    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART1, &USART_InitStructure);
	
	NVIC_InitTypeDef NVIC_InitrStructer;
	NVIC_InitrStructer.NVIC_IRQChannel=USART1_IRQn;
	NVIC_InitrStructer.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitrStructer.NVIC_IRQChannelPreemptionPriority=1;
	NVIC_InitrStructer.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&NVIC_InitrStructer);

    USART_Cmd(USART1, ENABLE);
}

// 发送AT指令到ESP8266
void USART_ESP8266_SendATCommand(char* command)
{
    while (*command)
    {
        while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
        USART_SendData(USART1, *command++);
    }
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    USART_SendData(USART1, '\r');
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    USART_SendData(USART1, '\n');
    Delay_ms(100); 
}
//连接wifi
void ESP8266_ConnectWiFi(char* ssid, char* password)
{
    char command[100];
    USART_ESP8266_SendATCommand("AT+CWMODE=1");
    sprintf(command, "AT+CWJAP=\"%s\",\"%s\"", ssid, password);
    USART_ESP8266_SendATCommand(command);
}
//连接MQTT
void ESP8266_ConnectMQTT(char* server, uint16_t port, char* client_id,char* username,char* password)
{
    char command[1000];
	//设置用户属性
    sprintf(command, "AT+MQTTUSERCFG=0,2,\"%s\",\"%s\",\"%s\",0,0,\"\"", client_id,username,password);
    USART_ESP8266_SendATCommand(command);
	Delay_s(3);
	//连接Broker
    sprintf(command, "AT+MQTTCONN=0,\"%s\",%d,1", server, port);
    USART_ESP8266_SendATCommand(command);
	Delay_s(3);
}
//向订阅的主题发送消息
void ESP8266_PublishMQTT(char* topic,uint8_t value)
{
    char command[100];
    sprintf(command, "AT+MQTTPUB=0,\"%s\",\"%d\",0,0", topic, value);
    USART_ESP8266_SendATCommand(command);
}
//解析EMQX发送的数据
uint8_t ESP8266_RecieveMQTT(char* data)
{
	//先解析是否是订阅的主题
	if(strstr(data,"control")!=NULL){
		if(strstr(data,"open")!=NULL){
			return 1;
		}
		else if(strstr(data,"close")!=NULL){
			return 2;
		}
	}
	return 0;
}

void USART1_IRQHandler(void)
{
	if(USART_GetFlagStatus(USART1,USART_FLAG_RXNE)==SET){
		char data=USART_ReceiveData(USART1);
		if(recieve_index<recieve_size-1){
			recieve_buf[recieve_index++]=data;
		}
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
	}
}
