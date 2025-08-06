#ifndef DHT11_H_
#define DHT11_H_

#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <string.h>

#define DHT_DDR  DDRG
#define DHT_PORT PORTG
#define DHT_PIN  PING
#define DHT_PIN_NUM 0

typedef enum  {
	OK,
	TIMEOUT,
	VALUE_ERROR
} state_define;

extern state_define dht11_main(uint8_t *data);

#endif /* DHT11_H_ */
