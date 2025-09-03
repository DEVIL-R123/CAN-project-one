#ifndef _ESP8266WIFI_H_
#define _ESP8266WIFI_H_


void USART_ESP8266_Init(void);
void USART_ESP8266_SendATCommand(char* command);
void ESP8266_PublishMQTT(char* topic,uint8_t value);
void ESP8266_ConnectMQTT(char* server, uint16_t port, char* client_id,char*username,char*password);
void ESP8266_ConnectWiFi(char* ssid, char* password);
uint8_t ESP8266_RecieveMQTT(char* data);

#endif

