#ifndef __DHT11_H
#define __DHT11_H

uint8_t DHT_Init(void);
uint8_t DHT_ReadData(uint8_t *humi, uint8_t *temp);

#endif
