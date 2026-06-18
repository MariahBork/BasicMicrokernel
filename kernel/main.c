#include "task.h"
#include "scheduler.h"
#include "memory.h"
#include "timer.h"
#include "trap.h"
#include "uart.h"

extern void trap_entry(void);

void task1(void) {
    while (1) {
        uart_print("Task 1 running\n");
        for (volatile int i = 0; i < 100000; i++);
    }
}

void task2(void) {
    while (1) {
        uart_print("Task 2 running\n");
        for (volatile int i = 0; i < 100000; i++);
    }
}

void kernel_main(void) {
    memory_init();
    uart_print("\n=== Preemptive Round-Robin Kernel ===\n");
    uart_print("Starting scheduler...\n");
    
    xTaskCreate(task1, 2048, 1);
    xTaskCreate(task2, 2048, 1);
    
    // CONFIGURA O VETOR DE TRAP
    __asm__ volatile ("csrw stvec, %0" :: "r"(trap_entry));
    
    // INICIALIZA O TIMER - ESSA LINHA É CRUCIAL!
    timer_init(1000000);
    
    scheduler_start();
    while (1);
}
