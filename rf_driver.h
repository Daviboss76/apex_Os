#ifndef RF_DRIVER_H
#define RF_DRIVER_H

#include <stdint.h>

// Pino do transmissor RF (Pino 4 do PORTB = Pino D12 no Arduino Nano)
#define RF_PIN 4 

// Tempos padrão do protocolo (em microsegundos)
#define TE_PULSE_US 370 // Tempo básico de pulso (Te)

void rf_init(void);
void rf_send_preamble(void);
void rf_send_bit_zero(void);
void rf_send_bit_one(void);
void rf_send_packet(uint64_t data, uint8_t bit_length);

#endif // RF_DRIVER_H

