/*
 * 01.LED_CONTROL.c
 *
 * Created: 2025-03-04 오후 4:25:34
 * Author : microsoft
 */ 

#define  F_CPU 16000000UL  // 16MHZ
#include <avr/io.h>
#include <util/delay.h>  // _delay_ms _delay_us
#include <avr/interrupt.h>
#include <stdio.h>		// printf
#include "button.h"
#include "led.h"
#include "uart0.h"
#include "extern.h"
#include "def.h"
#include "pwm.h"
// 선언 ----------------------------------------------------
void init_timer0(void);
void manual_mode(void);
void distance_check(void);
void auto_mode(void);
void set_motor_speed(int,int);
extern void auto_mode_check(void);
volatile uint16_t msec_count = 0;
volatile int ultrasonic_check_timer = 0;
volatile uint16_t avoid_timer = 0;
volatile uint16_t fnd_operate = 0;
volatile uint16_t I2C_LCD_clear_timer = 0;
volatile uint8_t is_backing_up = 0;      // 후진 중인지 여부
volatile uint16_t back_timer = 0;        // 후진 시작 시각 저장용
uint8_t buzzer_mode = BUZZER_NONE;

FILE OUTPUT = FDEV_SETUP_STREAM(UART0_transmit, NULL, _FDEV_SETUP_WRITE);

int func_index = MANUAL_MODE;
void (*pfunc[]) () =
{
	manual_mode,
	auto_mode
};

ISR(TIMER0_OVF_vect)
{
	TCNT0 = 6;
	msec_count++;
	ultrasonic_check_timer++;
	avoid_timer++;
	fnd_operate++;
	I2C_LCD_clear_timer++;
}



int main(void)
{
	init_timer0();
	init_timer1();
	init_button();
	init_uart0();
	init_uart1();
	init_fnd();
	init_L298N();
	init_ultrasonic();
	I2C_LCD_init();

	stdout = &OUTPUT;	
	sei();				
	while(1)
	{
		fnd_main();
		auto_mode_check();
		ultrasonic_trigger_left();
		ultrasonic_trigger_front();
		ultrasonic_trigger_right();
		
		if (func_index == MANUAL_MODE)
			manual_mode();
		else if (func_index == AUTO_MODE | func_index == DAERI_MODE)
			auto_mode();
	}
	return 0;
	
}



// AVR의 8bit counter timer0를 초기화한다.
// 임베디드/FPGA에서 가장 중요한건 초기화 -> init함수는 특히 신경쓰기!!
void init_timer0(void)
{
	// 분주 (divider / prescale)
	// 16MHz / 64 down!!
	// 16000000Hz / 64 = 250,000 Hz 로 만든다!
	// T(주기) = 1clock에 걸리는 시간 = 1 / 250000 = 0.000004sec = 0.004ms (4us)
	// 8bit timer overflow 발생 시 소요시간 = 0.004ms * 256 = 1.024ms = 0.001024sec
	//	-> interrupt를 정확하게 1ms마다 오게 하고싶으면, 
	//    사용자 지정으로 256이 아니라 250클록마다 인터럽트가 생기도록
	
	// TCMT0 초기값 설정
	TCNT0 = 6; // 정확히 1ms를 세기 위해 초기값을 0이 아니라 6으로 해준다. (250 펄스 이후에 인터럽트)
	
	// 분주비 설정 (64)
	TCCR0 |= 1 << CS02 | 0 << CS01 | 0 << CS00;
	
	// timer overflow interrupt 허용 (TIMER0 OVF)
	TIMSK |= 1 << TOIE0;	// 지역 인터럽트 허용

	
}

void manual_mode(void)			// 수동 mode
{
	switch (bt_data)
	{
		case 'W' :
		case 'w' :
			forward(700);	//4us x 500 = 0.002sec(2ms)
			break;
		case 'S' :
		case 's' :
			backward(700);	//4us x 500 = 0.002sec(2ms)
			break;
		case 'A' :
		case 'a' :
			turn_left(700); //4us x 700 = 0.0028sec(2.8ms)
			break;
		case 'D' :
		case 'd' :
			turn_right(700); //4us x 700 = 0.0028sec(2.8ms)
			break;
		case 'Z' :
		case 'z' :
			turn_back_left(700);
			break;
		case 'C' :
		case 'c' :
			turn_back_right(700);
			break;
		case 'Q' :
		case 'q' :
			stop();
			break;	
		default:
			break;	
	}
	func_index = MANUAL_MODE;
}		  
//void distance_check(void)		// 초음파 거리 측정
//{
	//
	//func_index = MODE_CHECK;
//}	

void auto_mode(void)
{
	int left_dist = ultrasonic_dist_left;
	int right_dist = ultrasonic_dist_right;
	int forward_dist = ultrasonic_dist_forward;

	int base_speed = 1000;
	int left_speed = base_speed;
	int right_speed = base_speed;

	// 후진 상태 유지 중이면 그대로 후진
	if (is_backing_up) {
		if (msec_count - back_timer < 300) {
			if (left_dist > right_dist)
			set_motor_backward_speed(300, 700);
			else
			set_motor_backward_speed(700, 300);
			} else {
			is_backing_up = 0;
			stop();
		}
		return;
	}

	// 후진 조건 진입
	if (forward_dist <= 10)
	{
		is_backing_up = 1;
		back_timer = msec_count;
		return;  // 후진 상태 진입만 하고 다음 루프에서 처리
	}
	// 전방 회피
	if (forward_dist <= 15) 
	{
		if(avoid_timer>=20)
		{
			if (left_dist > right_dist)
			{
				left_speed = 0;
				right_speed = 1000;
			}
			else
			{
				right_speed = 0;
				left_speed = 1000;
			}
			avoid_timer = 0;
		}
	}
	else if (forward_dist <=20)
	{
		int slow_factor = 40 - forward_dist;
		left_speed = right_speed = base_speed - (slow_factor * 10);
	}

	// 좌우 회피
	if (left_dist <= 15 && left_dist < right_dist) {
		int left_slow = 30 - left_dist;
		left_speed = 0;
		right_speed += (left_slow * 10);
	}
	else if (right_dist <= 15 && right_dist < left_dist) {
		int right_slow = 30 - right_dist;
		right_speed = 0;
		left_speed += (right_slow * 10);
	}

	// 범위 제한
	if (left_speed < 0) left_speed = 0;
	if (right_speed < 0) right_speed = 0;
	if (left_speed > 1000) left_speed = 1000;
	if (right_speed > 1000) right_speed = 1000;

	set_motor_speed(left_speed, right_speed);
}


