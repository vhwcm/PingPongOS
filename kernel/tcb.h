// PingPongOS - PingPong Operating System
// © Prof. Carlos A. Maziero, DINF UFPR
// Versão 2.1 -- 06/2026

// Este arquivo PODE/DEVE ser alterado.

// Descritor de tarefas (TCB - Task Control Block).

#ifndef __PPOS_TCB__
#define __PPOS_TCB__



// Task Control Block (TCB), infos sobre uma tarefa
struct task_t
{
    int id;         // identificador da tarefa
    char *name;     // nome da tarefa
    ctx_t context;  // contexto da tarefa
    int status;     // pronta, executando, ...
    void (*entry)(void *); // função que vai ser executada pela tarefa
    void *arg; // parametro que será recebido pela função entry ao executar a tarefa
  //  ...             // demais informações, a completar
};

struct task_t *task_atual;

#endif
