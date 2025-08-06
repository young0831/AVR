#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

// FND 7-Segment (공통 캐소드 기준, PORTC에 연결)
const uint8_t fnd_digits[10] = {
	0b00111111, // 0
	0b00000110, // 1
	0b01011011, // 2
	0b01001111, // 3
	0b01100110, // 4
	0b01101101, // 5
	0b01111101, // 6
	0b00000111, // 7
	0b01111111, // 8
	0b01101111  // 9
};

// FND 자리 선택 (PORTB4~7, LOW가 선택됨)
const uint8_t digit_select[4] = {0b11101111, 0b11011111, 0b10111111, 0b01111111};

volatile uint8_t fnd_numbers[4] = {1, 2, 3, 4}; // 4자리 숫자 저장 (예: 1234)
volatile uint8_t digit_index = 0; // 현재 선택된 자리
volatile uint8_t fnd_done = 0; // FND 표시 완료 여부

void buzzer_on() {
	PORTE |= (1 << PE3);  // 부저 ON (Active High)
}

void buzzer_off() {
	PORTE &= ~(1 << PE3); // 부저 OFF (Active High)
}

// FND 멀티플렉싱 (4자리 번갈아가며 표시)
ISR(TIMER0_COMP_vect) {
	PORTB = 0xFF; // 모든 자리 OFF (잔상 방지)
	PORTC = fnd_digits[fnd_numbers[digit_index]]; // 현재 자리 숫자 표시
	PORTB = digit_select[digit_index]; // 현재 자리 선택

	digit_index++;
	if (digit_index >= 4) {
		digit_index = 0; // 다시 첫 번째 자리로
	}
}

// FND 전체 숫자 변경 (1초마다 증가)
ISR(TIMER1_COMPA_vect) {
	static uint8_t counter = 0;
	
	if (counter < 10) {
		fnd_numbers[3] = counter;  // 일의 자리 숫자 변경
		counter++;
		} else if (counter == 10) {
		PORTC = 0x00; // FND OFF
		PORTB = 0xFF; // 모든 자리 OFF
		fnd_done = 1;
		counter++;
	}
}

void timer0_init() {
	TCCR0 |= (1 << WGM01) | (1 << CS02);  // CTC 모드, 64분주
	OCR0 = 250; // 약 1ms마다 자리 변경 (4자리 * 1ms = 4ms 주기)
	TIMSK |= (1 << OCIE0); // 타이머0 비교 인터럽트 활성화
}

void timer1_init() {
	TCCR1B |= (1 << WGM12);  // CTC 모드 설정
	TCCR1B |= (1 << CS12) | (1 << CS10);  // 1024 프리스케일러 설정
	OCR1A = 15625; // 1초마다 인터럽트 발생 (16MHz / 1024 / 1Hz)
	TIMSK |= (1 << OCIE1A); // 타이머1 비교 인터럽트 활성화
}

int main(void) {
	DDRC = 0xFF; // FND DATA 핀 출력 설정
	DDRB |= 0xF0; // PORTB4~7 (DIGIT 선택 핀) 출력 설정
	DDRE |= (1 << PE3); // 부저 출력 설정

	timer0_init(); // 타이머0 (FND 멀티플렉싱)
	timer1_init(); // 타이머1 (1초마다 숫자 변경)
	sei(); // 전역 인터럽트 활성화

	while (1) {
		if (fnd_done) { // FND가 끝났다면
			buzzer_on();
			_delay_ms(1000); // 부저 1초 울림
			buzzer_off();
			fnd_done = 0; // 다시 초기화 (재부팅 시 재사용 가능)
			while (1); // 무한 루프 (종료)
		}
	}
}
