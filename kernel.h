#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>
#include <stdbool.h>

// Definição dos estados do sistema
typedef enum {
    SYS_STATE_SLEEP,
    SYS_STATE_WAKEUP,
    SYS_STATE_PROCESS_BTN,
    SYS_STATE_TRANSMIT
} system_state_t;

// Estrutura para controle de Tarefas (Tasks)
typedef struct {
    void (*task_func)(void);
    uint32_t interval_ms;
    uint32_t last_run_ms;
    bool is_ready;
} task_t;

// Funções principais do Kernel
void kernel_init(void);
void kernel_register_task(uint8_t task_id, void (*func)(void), uint32_t interval);
void kernel_dispatch(void);
void kernel_yield_to_sleep(void);

#endif // KERNEL_H

