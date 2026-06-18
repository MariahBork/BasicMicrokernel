#include <stdint.h>
#include "scheduler.h"
#include "task.h"

// Variáveis globais (declaradas em scheduler.c)
static int current = 0;

static int round_robin(void) {
    extern int task_count;
    if (task_count == 0) return 0;
    return (current + 1) % task_count;
}

static sched_algo_t current_algo = round_robin;

void scheduler_set_algorithm(sched_algo_t algo) {
    if (algo) current_algo = algo;
}

int scheduler_current_task(void) {
    return current;
}

void yield(void) {
    extern TCB tasks[];
    extern int task_count;
    if (task_count < 2) return;
    int prev = current;
    int next = current_algo();
    if (prev == next) return;
    current = next;
    context_switch(tasks[prev].regs, tasks[next].regs);
}

void scheduler_start(void) {
    extern TCB tasks[];
    extern int task_count;
    if (task_count == 0) return;
    tasks[0].entry();
}

// Função adicionada para o escalonamento preemptivo
void schedule_from_trap(uint64_t *frame) {
    extern TCB tasks[];
    extern int task_count;
    if (task_count < 2) return;
    
    int prev = current;
    int next = current_algo();
    
    if (prev == next) return;
    
    // Salva contexto da task atual
    for (int i = 0; i < 31; i++) {
        tasks[prev].regs[i] = frame[i];
    }
    
    // Salva sepc
    unsigned long sepc_val;
    __asm__ volatile ("csrr %0, sepc" : "=r"(sepc_val));
    tasks[prev].sepc = sepc_val;
    
    // Troca para próxima task
    current = next;
    
    // Restaura contexto da nova task
    for (int i = 0; i < 31; i++) {
        frame[i] = tasks[next].regs[i];
    }
    
    // Restaura sepc
    __asm__ volatile ("csrw sepc, %0" :: "r"(tasks[next].sepc));
}
