#include "ultrasonic.h"


volatile uint8_t timer2_ovf_right;
volatile uint8_t timer2_ovf_left;
volatile uint8_t timer2_ovf_forward;
volatile uint16_t echoStart[3];
volatile int ultrasonic_dist_right;
volatile int ultrasonic_dist_left;
volatile int ultrasonic_dist_forward;
volatile int ultrasonic_check_timer;
volatile uint8_t scm_L[20];
volatile uint8_t scm_M[20];
volatile uint8_t scm_R[20];
ISR(TIMER2_OVF_vect) {
	
	timer2_ovf_left++;
	timer2_ovf_forward++;
	timer2_ovf_right++;
}

ISR(INT4_vect) {
	if (ECHO_PIN & (1 << ECHO_LEFT))
	{
		echoStart[0] = TCNT2;
		timer2_ovf_left = 0;
	}
	else
	{
		int count = TCNT2 - echoStart[0] + (timer2_ovf_left * 255);
		ultrasonic_dist_left = (1000000.0 * count * 1024) / F_CPU / 58;
		sprintf(scm_R,"dis_L= %dcm", ultrasonic_dist_left);
	}
}

ISR(INT5_vect) {
	if (ECHO_PIN & (1 << ECHO_FRONT))
	{
		echoStart[1] = TCNT2;
		timer2_ovf_forward = 0;
	}
	else
	{
		int count = TCNT2 - echoStart[1] + (timer2_ovf_forward * 255);
		ultrasonic_dist_forward = (1000000.0 * count * 1024) / F_CPU / 58;
		sprintf(scm_M,"dis_M= %dcm", ultrasonic_dist_forward);
	}
}

ISR(INT6_vect) {
	if (ECHO_PIN & (1 << ECHO_RIGHT))
	{
		echoStart[2] = TCNT2;
		timer2_ovf_right = 0;
	}
	else
	{
		int count = TCNT2 - echoStart[2] + (timer2_ovf_right * 255);
		ultrasonic_dist_right = (1000000.0 * count * 1024) / F_CPU / 58;
		sprintf(scm_L,"dis_R= %dcm", ultrasonic_dist_right);
	}
}

void init_ultrasonic() {
	TRIG_DDR |= (1 << TRIG_LEFT) | (1 << TRIG_FRONT) | (1 << TRIG_RIGHT);
	ECHO_DDR &= ~((1 << ECHO_LEFT) | (1 << ECHO_FRONT) | (1 << ECHO_RIGHT));

	EICRB |= (1 << ISC40) | (1 << ISC50) | (1 << ISC60);
	TCCR2 |= (1 << CS22) | (1 << CS20);	// 1024
	EIMSK |= (1 << INT4) | (1 << INT5) | (1 << INT6);
	TIMSK |= (1 << TOIE2);
}

void ultrasonic_trigger_left(void)
{
	TRIG_PORT_LEFT &= ~(1 << TRIG_LEFT);
	_delay_us(1);
	TRIG_PORT_LEFT |= (1 << TRIG_LEFT);
	_delay_us(15);
	TRIG_PORT_LEFT &= ~(1 << TRIG_LEFT);

}

void ultrasonic_trigger_front(void)
{
	TRIG_PORT_FRONT &= ~(1 << TRIG_FRONT);
	_delay_us(1);
	TRIG_PORT_FRONT |= (1 << TRIG_FRONT);
	_delay_us(15);
	TRIG_PORT_FRONT &= ~(1 << TRIG_FRONT);

}

void ultrasonic_trigger_right(void)
{
	TRIG_PORT_RIGHT &= ~(1 << TRIG_RIGHT);
	_delay_us(1);
	TRIG_PORT_RIGHT |= (1 << TRIG_RIGHT);
	_delay_us(15);
	TRIG_PORT_RIGHT &= ~(1 << TRIG_RIGHT);

}

void distance_ultrasonic(void)
{
	if(ultrasonic_check_timer >= 500)
	{
		ultrasonic_check_timer = 0;
		printf("%s\n%s\n%s\n",scm_L,scm_M,scm_R);
		ultrasonic_trigger_left();
		ultrasonic_trigger_front();
		ultrasonic_trigger_right();
		
	}
}
