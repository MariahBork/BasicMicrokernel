#include "timer.h"
#include "uart.h"

static uint64_t tick_interval = 1000000;

static inline void sbi_set_timer(uint64_t stime_value) {
    __asm__ volatile (
        "mv a0, %0\n"
        "li a7, 0\n"
        "ecall\n"
        :: "r"(stime_value)
        : "a0", "a7"
    );
}

void timer_next(void) {
    uart_print("[DEBUG] Entrou no timer_next\n");
    uint64_t now;
    __asm__ volatile ("rdtime %0" : "=r"(now));
    sbi_set_timer(now + tick_interval);
    uart_print("[DEBUG] timer_next finalizado\n");
}

void timer_init(uint64_t interval) {
    uart_print("[DEBUG] Entrou no timer_init\n");
    
    if (interval != 0) {
        tick_interval = interval;
    }
    
    unsigned long sie;
    __asm__ volatile ("csrr %0, sie" : "=r"(sie));
    sie |= (1 << 5);
    __asm__ volatile ("csrw sie, %0" :: "r"(sie));
    
    unsigned long sstatus;
    __asm__ volatile ("csrr %0, sstatus" : "=r"(sstatus));
    sstatus |= (1 << 1);
    __asm__ volatile ("csrw sstatus, %0" :: "r"(sstatus));
    
    timer_next();
    uart_print("[DEBUG] timer_init finalizado\n");
}
