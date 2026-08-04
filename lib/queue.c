// PingPongOS - PingPong Operating System
// © Prof. Carlos A. Maziero, DINF UFPR
// Versão 2.1 -- 06/2026
#include <stdlib.h>
#include "queue.h"
// Este arquivo PODE/DEVE ser alterado.

// Implementação do TAD fila genérica

struct node {
  struct node* next_node;
  void *data;
};


struct queue_t {
  struct node* head;
  struct node* it;
  struct node* tail;
  unsigned int size;
};


struct queue_t *queue_create() {
  struct queue_t* q = malloc(sizeof(struct queue_t));
  if (q == NULL) {
    return null;
  }
  q->head = NULL;
  q->it = NULL;
  q->tail = NULL;
  q->size = 0;

  return q;
}


int queue_destroy(struct queue_t *queue) {
  if (queue == NULL) {
    return NOERROR;
  }

  node *p = queue->head;
  while (p != NULL) {
    struct node *next = p->next_node;
    free(p);
    p = next;
  }

  free(queue);
  return NOERROR;
};


int queue_add(struct queue_t *queue, void *item) {
  if (queue == NULL || item == NULL) {
    return ERROR;
  }

  struct node *p = malloc(sizeof(struct node));
  p->data = item;
  p->next_node = NULL;
  if (queue->head == NULL) {
    queue->head = p;
  } else {
    queue->tail->next_node = p;
  }
  queue->tail = p;
  queue->it = item;
  queue->size++;

  return NOERROR;
}

int queue_size(struct queue_t *queue) {
  if (queue == NULL) {
    return ERROR;
  }
  return queue->size;
}



















