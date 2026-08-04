// PingPongOS - PingPong Operating System
// © Prof. Carlos A. Maziero, DINF UFPR
// Versão 2.1 -- 06/2026
#include "queue.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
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

struct node* node_create(void* item) {
  struct node* node = malloc(sizeof(struct node));
  if (node == NULL || item == NULL) {
    return NULL;
  }
  node->data = item;
  node->next_node = NULL;
  return node;
}

struct queue_t *queue_create() {
  struct queue_t* q = malloc(sizeof(struct queue_t));
  if (q == NULL) {
    return NULL;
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

  struct node *p = queue->head;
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
  struct node *p = node_create(item);
  if (queue->head == NULL) {
    queue->head = p;
  } else {
    queue->tail->next_node = p;
  }
  queue->tail = p;
  queue->it = p;
  queue->size++;

  return NOERROR;
}

int queue_del(struct queue_t *queue, void *item) {
  if (queue == NULL || item == NULL) {
    return ERROR;
  }

  struct node *p = queue->head;
  // edge case, item ta na head
  // fora do loop porque é mais eficiente
  if (p->data == item) {
    queue->head = p->next_node;
    if (queue->it == p) {
        queue->it = p->next_node;
    }

    // se é head e tail, então fila fica vazia;
    if (p == queue->tail) {
      queue->tail = NULL;
    }
    free(p);
    queue->size--;
    return NOERROR;
  }


  while (p != NULL) {
    struct node *old_node =  p;
    p = p->next_node;
    if (p->data == item) {
      old_node->next_node = p->next_node;
      if (queue->it == p) {
        queue->it = p->next_node;
      }
      if (p == queue->tail) {
        queue->tail = old_node;
      }
      free(p);
      queue->size--;
      return NOERROR;
    }
  }

  return ERROR;
}

bool queue_has(struct queue_t *queue, void *item) {
  if (queue == NULL || item == NULL) {
    return FALSE;
  }

  struct node *p = queue->head;
  while (p != NULL) {
    if (p->data == item) {
      return TRUE;
    }
    p = p->next_node;
  }

  return FALSE;
}

int queue_size(struct queue_t *queue) {
  if (queue == NULL) {
    return ERROR;
  }
  return queue->size;
}


void *queue_head(struct queue_t *queue) {
  if (queue == NULL || queue->size == 0) {
    return NULL;
  }

  queue->it = queue->head;
  return queue->it->data;
}

void *queue_next(struct queue_t *queue)
{
  if (queue == NULL || queue->it == NULL)
    return NULL;

  queue->it = queue->it->next_node;

  if (queue->it == NULL)
    return NULL;

  return queue->it->data;
}

void *queue_item(struct queue_t *queue) {
  if (queue == NULL || queue->size == 0) {
    return NULL;
  }

  return queue->it->data;
}

void queue_print(char *name, struct queue_t *queue, void(func)(void *))
{
  printf("%s: ", name);

  if (queue == NULL) {
    printf("undef\n");
    return;
  }

  printf("[ ");

  struct node *p = queue->head;
  while (p != NULL) {
    if (func != NULL)
      func(p->data);
    else
      printf("undef");

    if (p->next_node != NULL)
      printf(" ");

    p = p->next_node;
  }

  printf(" ] (%u items)\n", queue->size);
}


















