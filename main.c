#include <stdio.h>
#include <unistd.h>
#include "kernel.h"
#include "rf_driver.h"
#include "keeloq.h"

// Simulação de loop principal para teste no PC
int main(void) {
    printf("=== Testando Apex OS Kernel no PC ===\n\n");

    // 1. Inicializa o Kernel e os Drivers
    kernel_init();
    rf_init();

    printf("[KERNEL] Sistema inicializado com sucesso.\n");

    // 2. Simula um clique de botão disparando o envio
    uint32_t serial = 0x1A2B3C4D;
    uint32_t counter = 1;
    uint64_t master_key = 0x0123456789ABCDEF;

    printf("\n[BTNTASK] Botao pressionado! Gerando Rolling Code...\n");
    uint32_t encrypted_code = keeloq_encrypt(counter, master_key);
    
    // Monta o pacote de 64 bits (32 bits de ID + 32 bits encriptados)
    uint64_t packet = ((uint64_t)serial << 32) | encrypted_code;

    printf("[KEELOQ] Serial: 0x%X | Contador: %u\n", serial, counter);
    printf("[KEELOQ] Hash Gerado: 0x%X\n", encrypted_code);
    
    printf("\n[RFDRIVER] Transmitindo pacote via radio 433MHz...\n");
    rf_send_packet(packet, 64);

    printf("\n[KERNEL] Transmissao concluida. Entrando em Sleep Mode...\n");
    kernel_yield_to_sleep();

    return 0;
}

