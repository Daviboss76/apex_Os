#include "rf_driver.h"
#include <stdio.h>

#ifdef __AVR__
  #include <avr/io.h>
  #include <util/delay.h>
#else
  #include <unistd.h>
  #define _delay_us(us) usleep(us)
  static unsigned char PORTB = 0;
  static unsigned char DDRB = 0;
#endif

void rf_init(void) {
    DDRB |= (1 << RF_PIN);
    PORTB &= ~(1 << RF_PIN);
}

void rf_send_preamble(void) {
    printf("[RF] Enviando Preambulo de Sincronizacao...\n");
    for (uint8_t i = 0; i < 12; i++) {
        PORTB |= (1 << RF_PIN);
        _delay_us(TE_PULSE_US);
        PORTB &= ~(1 << RF_PIN);
        _delay_us(TE_PULSE_US);
    }
    _delay_us(TE_PULSE_US * 10);
}

void rf_send_bit_zero(void) {
    PORTB |= (1 << RF_PIN);
    _delay_us(TE_PULSE_US * 2);
    PORTB &= ~(1 << RF_PIN);
    _delay_us(TE_PULSE_US);
}

void rf_send_bit_one(void) {
    PORTB |= (1 << RF_PIN);
    _delay_us(TE_PULSE_US);
    PORTB &= ~(1 << RF_PIN);
    _delay_us(TE_PULSE_US * 2);
}

void rf_send_packet(uint64_t data, uint8_t bit_length) {
    rf_send_preamble();

    printf("[RF] Transmitindo %d bits no ar: ", bit_length);
    for (int8_t i = bit_length - 1; i >= 0; i--) {
        if ((data >> i) & 1) {
            rf_send_bit_one();
            printf("1");
        } else {
            rf_send_bit_zero();
            printf("0");
        }
    }
    printf("\n");
}

