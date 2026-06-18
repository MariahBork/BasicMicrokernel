#include "trap.h"
#include "timer.h"
#include "scheduler.h"
#include "uart.h"

void trap_handler(uint64_t *frame) {
    uart_print("[DEBUG] Entrou no trap_handler\n");
    
    unsigned long scause;
    __asm__ volatile ("csrr %0, scause" : "=r"(scause));
    
    uart_print("[DEBUG] scause lido: ");
    // Não vamos printar o número hexa para não complicar, só vamos verificar
    
    // Verifica se é interrupção (bit 63 = 1)
    if (scause & (1UL << 63)) {
        uart_print("[DEBUG] É uma interrupção\n");
        long code = scause & 0xFF;
        
        uart_print("[DEBUG] Código da interrupção: ");
        // Imprime o código (simplificado, sem conversão para hexa)
        // Vamos usar um truque: printar como número decimal
        // Como não temos print_int, vamos apenas verificar se é 5
        
        if (code == 5) {
            uart_print("[DEBUG] É interrupção de timer! (código 5)\n");
            
            uart_print("[DEBUG] Chamando timer_next()...\n");
            timer_next();
            uart_print("[DEBUG] timer_next() retornou\n");
            
            uart_print("[DEBUG] Chamando schedule_from_trap()...\n");
            schedule_from_trap(frame);
            uart_print("[DEBUG] schedule_from_trap() retornou\n");
        } else {
            uart_print("[DEBUG] Código diferente de 5. Ignorando.\n");
        }
    } else {
        uart_print("[DEBUG] Não é interrupção. É exceção. Ignorando.\n");
    }
    
    uart_print("[DEBUG] trap_handler finalizado\n");
}
