#ifndef TASK_H
#define TASK_H

#include <stdint.h>

#define MAX_TASKS 8

typedef struct {
    uint64_t regs[31];      // Registradores x1 a x31 (x0 é sempre zero)
    uint64_t sepc;          // Endereço de retorno para modo preemptivo
    void (*entry)(void);    // Função da task
    int priority;           // Prioridade (não usado no Round-Robin)
    int state;              // Estado da task
    uint8_t *stack;         // Ponteiro para a stack
    uint64_t stack_size;    // Tamanho da stack
} TCB;

extern TCB tasks[MAX_TASKS];
extern int task_count;

void xTaskCreate(void (*task)(void), uint64_t stack_size, int priority);

#endif
