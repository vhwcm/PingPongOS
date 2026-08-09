// PingPongOS - PingPong Operating System

// Este arquivo PODE/DEVE ser alterado.

// Dispatcher: gerencia os estados das tarefas.

#include "../context/ctx.h"
#include "tcb.h"

void dispatcher_init()
{
}

void dispatcher_term()
{
}

void dispatcher()
{
}

int task_switch(struct task_t *task) {
    if (task == NULL) {
        task = ultima_task_criada;
    }
    ctx_switch(task_atual->context, task->context);
    task_atual = task;
}
