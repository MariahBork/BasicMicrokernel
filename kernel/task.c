#include "task.h"
#include "memory.h"

TCB tasks[MAX_TASKS];
int task_count = 0;

void xTaskCreate(void (*task)(void), uint64_t stack_size, int priority) {
    if (task_count >= MAX_TASKS) return;
    
    TCB *t = &tasks[task_count++];
    
    t->entry = task;
    t->priority = priority;
    t->state = 0;
    t->stack_size = stack_size;
    
    // Aloca a stack para a task
    t->stack = (uint8_t*) kmalloc(stack_size);
    if (!t->stack) {
        task_count--;  // desfaz a criação
        return;
    }
    
    // Configura o stack pointer (stack cresce para baixo)
    uint64_t *sp = (uint64_t *)(t->stack + stack_size);
    
    // Inicializa o contexto (para modo cooperativo)
    t->regs[0] = (uint64_t)task;   // ra
    t->regs[1] = (uint64_t)sp;     // sp
    
    // Inicializa o sepc (para modo preemptivo)
    t->sepc = (uint64_t)task;
}
