// PingPongOS - PingPong Operating System
// © Prof. Carlos A. Maziero, DINF UFPR
// Versão 2.1 -- 06/2026
#include "queue.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

// Implementação do TAD fila genérica

struct node {
  struct node* next_node;
  void *data;
};

struct queue_t {
  struct node* head;
  struct node* tail;
  struct node* it;
  unsigned int size;
};

// cria um nó com o item indicado; retorna NULL em caso de erro
static struct node* node_create(void* item) {
  struct node* node = malloc(sizeof(struct node));
  if (node == NULL) {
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
  q->tail = NULL;
  q->it = NULL;
  q->size = 0;

  return q;
}

int queue_destroy(struct queue_t *queue) {
  if (queue == NULL) {
    return ERROR;
  }

  struct node *p = queue->head;
  while (p != NULL) {
    struct node *next = p->next_node;
    free(p);
    p = next;
  }

  free(queue);
  return NOERROR;
}

int queue_add(struct queue_t *queue, void *item) {
  if (queue == NULL || item == NULL) {
    return ERROR;
  }

  struct node *p = node_create(item);
  if (p == NULL) {
    return ERROR;
  }

  if (queue->head == NULL) {
    // primeiro item: ajusta o iterador para ele
    queue->head = p;
    queue->it = p;
  } else {
    queue->tail->next_node = p;
  }
  queue->tail = p;
  queue->size++;

  return NOERROR;
}

int queue_del(struct queue_t *queue, void *item) {
  if (queue == NULL || item == NULL) {
    return ERROR;
  }

  struct node *p = queue->head;
  struct node *prev = NULL;

  while (p != NULL) {
    if (p->data == item) {
      // desliga o nó da fila
      if (prev == NULL) {
        queue->head = p->next_node;
      } else {
        prev->next_node = p->next_node;
      }

      // ajusta a cauda se removemos o último
      if (p == queue->tail) {
        queue->tail = prev;
      }

      // se o iterador aponta para o item removido, avança para o próximo
      if (queue->it == p) {
        queue->it = p->next_node;
      }

      free(p);
      queue->size--;
      return NOERROR;
    }
    prev = p;
    p = p->next_node;
  }

  return ERROR;
}

bool queue_has(struct queue_t *queue, void *item) {
  if (queue == NULL || item == NULL) {
    return false;
  }

  struct node *p = queue->head;
  while (p != NULL) {
    if (p->data == item) {
      return true;
    }
    p = p->next_node;
  }

  return false;
}

int queue_size(struct queue_t *queue) {
  if (queue == NULL) {
    return ERROR;
  }
  return queue->size;
}

void *queue_head(struct queue_t *queue) {
  if (queue == NULL) {
    return NULL;
  }
  queue->it = queue->head;
  return queue_item(queue);
}

void *queue_next(struct queue_t *queue) {
  if (queue == NULL || queue->it == NULL) {
    return NULL;
  }
  queue->it = queue->it->next_node;
  return queue_item(queue);
}

void *queue_item(struct queue_t *queue) {
  if (queue == NULL || queue->it == NULL) {
    return NULL;
  }
  return queue->it->data;
}

void queue_print(char *name, struct queue_t *queue, void(func)(void *)) {
  printf("%s: ", name);

  if (queue == NULL) {
    printf("undef\n");
    return;
  }

  printf("[");

  struct node *p = queue->head;
  while (p != NULL) {
    printf(" ");
    if (func != NULL) {
      func(p->data);
    } else {
      printf("undef");
    }
    p = p->next_node;
  }

  printf(" ] (%u items)\n", queue->size);
}
