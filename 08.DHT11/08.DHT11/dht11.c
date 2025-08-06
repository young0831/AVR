#include "dht11.h"

static uint8_t us_count = 0;  // 타이머 카운터
static state_define state = OK;

static void us_count_up(void) {
	_delay_us(2);
	us_count += 2;
}

state_define dht11_main(uint8_t *data) {
	memset(data, 0, sizeof(data)*5);  // 데이터 배열 초기화

	// Step 1: Start Signal
	DHT_DDR |= (1 << DHT_PIN_NUM);  // OUTPUT
	DHT_PORT &= ~(1 << DHT_PIN_NUM); // LOW
	_delay_ms(20);
	DHT_PORT |= (1 << DHT_PIN_NUM);  // HIGH
	_delay_us(40);
	DHT_DDR &= ~(1 << DHT_PIN_NUM);  // INPUT

	// Step 2: Response Signal Check
	us_count = 0;
	while (DHT_PIN & (1 << DHT_PIN_NUM)) // HIGH 상태 체크
	{
		us_count_up();
		if (us_count > 50) return TIMEOUT;
	}

	us_count = 0;
	while (!(DHT_PIN & (1 << DHT_PIN_NUM))) // LOW 상태 체크
	{ 
		us_count_up();
		if (us_count > 100) return TIMEOUT;
	}

	us_count = 0;
	while (DHT_PIN & (1 << DHT_PIN_NUM)) { // HIGH 상태 체크
		us_count_up();
		if (us_count > 100) return TIMEOUT;
	}

	// Step 3: 데이터 수신 (5 bytes)
	for (uint8_t i = 0; i < 5; i++)
	{
		for (int j = 7; j >= 0; j--)
		{
			us_count = 0;
			while (!(DHT_PIN & (1 << DHT_PIN_NUM)))
			{ // LOW 유지
				us_count_up();
				if (us_count > 70)
				return TIMEOUT;
			}

			us_count = 0;
			while (DHT_PIN & (1 << DHT_PIN_NUM))
			{ // HIGH 유지
				us_count_up();
				if (us_count > 90)
					return TIMEOUT;
				
			}
			
			if (us_count >= 40)
				data[i] |= (1 << j);
			else
				data[i] &= ~(1 << j);
		}
	}

	// Step 4: Checksum 검증
	if (data[4] != (data[0] + data[1] + data[2] + data[3]))
		return VALUE_ERROR;
	_delay_us(60);

	return OK;
}
