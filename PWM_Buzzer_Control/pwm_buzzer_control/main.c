/*
 * main.c
 *
 * Created: 2021-04-05 오전 10:46:57
 * Author : kcci
 */ 

#define F_CPU	16000000UL
#include <avr/io.h>
#include <util/delay.h>

extern void Music_Player(int *tone, int *Beats);
extern void init_speaker(void);

extern int washing_machine[];
extern int washing_machine_beat[];

extern int mcdonalds_melody[];
externint mcdonalds_beat[]
// PE3 (OC3A) PWM 출력 사용.
// 16bit Timer/Counter
// OCR3A값이 같아지면 Low 출력.

int main(void)
{
	init_speaker();	

	while(1)
	{

		Music_Player(washing_machine,washing_machine_beat);
		_delay_ms(2000);
	}
}
