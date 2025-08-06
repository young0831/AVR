/*
 * ultrasonic.c
 *
 * Created: 2025-03-12 오후 2:51:21
 *  Author: microsoft
 */ 

#include "ultrasonic.h"
extern volatile int ultrasonic_check_timer;

void init_ultrasonic();
void trigger_ultrasonic();
void distance_ultrasonic();
void distance_led();
volatile int ultrasonic_dis=0;
volatile char scm[50];
// p278 표 12-3
// PE4: 외부 INT4 초음파 센서의 rising,falling edge 둘다 INT가ISR(INT4_vect)로 들어 온다.
//결국 2번(상승 :1 하강:1) 들어 온다.
ISR(INT4_vect) // rising edge 
{
	//1   rising edge 일때 INT
	if(ECHO_PIN & 1 << ECHO)
	{
		TCNT1=0; //Timer 1번 H/W counter를 clear
	}
	else // falling edge 일때 INT
	{
		//ECHO핀에 들어온 PULSE 개수를 us로 환산
		ultrasonic_dis = 1000000.0 *TCNT1 * 1024 / F_CPU;
		//ex) TCNT에 10이 들어 있다고 가정 하자
		// 15.625kHz 의 한 주기 64us이다
		// 0.000064sec(64us) * 10 ==> 0.00064sec(640us)
		// 640us / 58us(1cm 이동하는데 소요 시간) ==> 11cm이다.
		//--- 1cm : 58us
		ultrasonic_dis /= 58;
		sprintf(scm, "dis : %d cm \n",ultrasonic_dis);
	}
	//2  falling edge 일때 INT
}

void init_ultrasonic(void)
{
	TRIG_DDR |= 1 << TRIG;
	ECHO_DDR &= ~(1 << TRIG); // input mode ECHO_DDR &= 0b11111011
	//p289 표 12-6
	// 0 1 : 상승엣지 (rising edge)와 하강(falling edge) 둘다 INT를 띄우도록 요청
	EICRB |= 0 << ISC41 | 1 << ISC40;
	//16bit timer1번을 설정을 해서 사용 65535 max : 0xffff
	// 16MHz 를 1024로 분주 16000000Hz / 1024->15625Hz -> 15.625Khz
	//1주기 T(주기) = 1/f -> 1/15625 = 0.000064sec ==> 64us  
	TCCR1B |= 1 << CS12 | 1 << CS10; // 1024로 분주
	EIMSK |= 1 << INT4;	// EXTERNAL int 4 (echo pin) 
}

void trigger_ultrasonic()
{
	TRIG_PORT &= ~(1 << TRIG); // LOW
	_delay_us(1);
	TRIG_PORT |= 1 << TRIG;  // HIGH
	_delay_us(15);	//규격에는 10us인데 여유를 둬서 15us를 쓴다
	TRIG_PORT &= ~(1 << TRIG); // LOW
	
}

void distance_ultrasonic()
{
	if(ultrasonic_check_timer >= 1000) // 1초
	{
		ultrasonic_check_timer = 0;
		printf("%s", scm);
		trigger_ultrasonic();
	}
}

void distance_led(){
if (ultrasonic_dis < 1) {
	PORTA = 0x00; // LED OFF
	} else if (ultrasonic_dis < 3) {
	PORTA = 0b00000001; // LED0 ON
	} else if (ultrasonic_dis < 6) {
	PORTA = 0b00000011; // LED0, LED1 ON
	} else if (ultrasonic_dis < 9) {
	PORTA = 0b00000111; // LED0, LED1, LED2 ON
	} else if (ultrasonic_dis < 12) {
	PORTA = 0b00001111; // LED0~LED3 ON
	} else if (ultrasonic_dis < 15) {
	PORTA = 0b00011111; // LED0~LED4 ON
	} else if (ultrasonic_dis < 18) {
	PORTA = 0b00111111; // LED0~LED5 ON
	} else if (ultrasonic_dis < 21) {
	PORTA = 0b01111111; // LED0~LED6 ON
	} else {
	PORTA = 0b11111111; // LED0~LED7 ON
	}
}