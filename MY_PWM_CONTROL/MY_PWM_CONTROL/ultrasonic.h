/*
 * ultrasonic.h
 *
 * Created: 2025-03-12 오후 2:51:34
 *  Author: microsoft
 */ 


#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_
#define  F_CPU 16000000UL  // 16MHZ
#include <avr/io.h>
#include <util/delay.h>  // _delay_ms _delay_us
#include <avr/interrupt.h>	//sei()등

#define TRIG 4
#define TRIG_PORT	PORTG
#define TRIG_DDR	DDRG

#define ECHO		4
#define ECHO_PIN	PINE // External INT 4
#define ECHO_DDR	DDRE


#define  F_CPU 16000000UL  // 16MHZ
#include <avr/io.h>
#include <util/delay.h>  // _delay_ms _delay_us
#include <avr/interrupt.h>	//sei()등
#include <stdio.h>
#include <string.h>
#endif /* ULTRASONIC_H_ */