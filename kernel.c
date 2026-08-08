#include "kernel.h"
#include <stdio.h>

#ifdef __AVR__
  #include <avr/io.h>
  #include <avr/interrupt.h>
  #include <avr/sleep.h>
#else
  // Stubs e simulações para compilação nativa no PC
  #define set_sleep_mode(x)
  #define sleep_enable()
  #define sleep_cpu()
  #define sleep_disable()
  #define SLEEP_MODE_PWR_DOWN 0
  #define ADCSRA volatile_adcsra
  #define ADEN 7
  static unsigned char volatile_adcsra = 0;
  static inline void sei(void) {}
#endif

#define MAX_TASKS 3

static task_t task_list[MAX_TASKS];
static volatile uint32_t system_ticks = 0;
static system_state_t current_state = SYS_STATE_WAKEUP;

#ifdef __AVR__
ISR(TIMER1_COMPA_vect) {
    system_ticks++;
}
#endif

void kernel_init(void) {
#ifdef __AVR__
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    OCR1A = 249;
    TIMSK1 |= (1 << OCIE1A);
    sei();
#endif
    current_state = SYS_STATE_WAKEUP;
}

void kernel_register_task(uint8_t task_id, void (*func)(void), uint32_t interval) {
    if (task_id < MAX_TASKS) {
        task_list[task_id].task_func = func;
        task_list[task_id].interval_ms = interval;
        task_list[task_id].last_run_ms = 0;
        task_list[task_id].is_ready = true;
    }
}

void kernel_dispatch(void) {
    uint32_t current_ms = system_ticks;

    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_list[i].task_func && task_list[i].is_ready) {
            if ((current_ms - task_list[i].last_run_ms) >= task_list[i].interval_ms) {
                task_list[i].task_func();
                task_list[i].last_run_ms = current_ms;
            }
        }
    }
}

void kernel_yield_to_sleep(void) {
    set_sleep_mode(SLEEP_MODE_PWR_DOWN);
    sleep_enable();
    ADCSRA &= ~(1 << ADEN);
    
    sleep_cpu();

    sleep_disable();
    ADCSRA |= (1 << ADEN);
}

