#include "tcb.h"
#include "task.h"
#include "memory.h"
#include "../context/ctx.h"
// PingPongOS - PingPong Operating System

// Este arquivo PODE/DEVE ser alterado.

// Gerência básica de tarefas.

unsigned int id_da_vez = 0;

void task_init()
{
    struct task_t* task_kernel = mem_alloc(sizeof(struct task_t));
    task_kernel->id = 0;
    task_kernel->name = "kernel";
}

struct task_t *task_create(char *name,
                           void (*entry)(void *),
                           void *arg) {

    if (name == NULL) {
        return NULL;
    }
    struct task_t* task = mem_alloc(sizeof(struct task_t));
    if (task == NULL) {
        return NULL;
    }
    struct ctx_t* ctx = mem_alloc(sizeof(struct ctx_t));
    task->context = ctx_create(ctx, entry, arg, stask, size);
    task->name = name;
    task->entry = entry;
    task->arg = arg;
    task->id = id_da_vez++;
    task->status = DORMINDO;

    ultima_task_criada = task;

    return task;
}


void task_term()
{

}
// destrói uma tarefa e libera seus recursos; somente deve atuar sobre tarefas
// terminadas. Retorno: NOERROR (0) ou ERROR (<0).
// Esta função destrói um descritor de tarefa e libera seus recursos (pilha e TCB).
int task_destroy(struct task_t *task) {
    if (task == NULL || task->status != TERMINADO)  {
        return ERROR;
    }

    if (task->context != NULL) {
        mem_free(task->context);
    }
    mem_free(task);
    return NOERROR;
}

// informa o ID de uma tarefa (ou da tarefa atual se task == NULL)
int task_id(struct task_t *task) {
    if (task == NULL) {
        return task_atual->id; // aqui tem que retornar da tarefa atual... não sei como acessar por enquanto
    }

    return task->id;
}

// informa o nome de uma tarefa (ou da tarefa atual se task == NULL)
char *task_name(struct task_t *task) {
    if (task == NULL) {
        return task_atual->name;
    }
    return task->name;
}

// a tarefa atual libera a CPU e volta para a fila de prontas; a execução
// retorna ao núcleo/dispatcher.
void task_yield() {

}

// suspende a tarefa atual até que a tarefa task termine; a execução retorna
// ao núcleo/dispatcher. Se a tarefa task já terminou, retorna sem suspender.
// Retorno: exit code tarefa que terminou ou ERROR.
int task_wait(struct task_t *task);

// suspende a tarefa atual por t milissegundos; a execução retorna ao
// núcleo/dispatcher.
void task_sleep(int t);

// encerra a execução da tarefa atual, informando um código de encerramento
// (exit_code); a execução retorna ao núcleo/dispatcher.
void task_exit(int exit_code);


