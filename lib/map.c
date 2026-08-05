// PingPongOS - PingPong Operating System
// © Prof. Carlos A. Maziero, DINF UFPR
// Versão 2.1 -- 06/2026
#include "map.h"
#include <stdlib.h>
#include <stdio.h>

// Este arquivo PODE/DEVE ser alterado.

// Implementação do TAD Mapa de objetos

struct map_t {
    unsigned int size;
    void **items;
};

// Cria um mapa para até N objetos, com IDs entre 0 e N-1.
// Retorno: ponteiro para o mapa ou NULL (erro)
struct map_t *map_create(int size) {
    struct map_t *map = malloc(sizeof(struct map_t));
    if (map == NULL) {
        return NULL;
    }
    map->size = size;
    map->items = calloc(sizeof(void *) * size);
    return map;
}

// destrói um mapa existente (mas não destrói os objetos).
// Retorno: 0 em sucesso ou -1 (erro)
int map_destroy(struct map_t *map) {
    if (map == NULL) {
        return -1;
    }

    if (map->items != NULL) {
        free(map->items);
    }
    free(map);
}

// Registra um objeto no mapa, retornando seu ID.
// Retorno: ID atribuído ao objeto ou -1 (erro).
int map_put(struct map_t *map, void *object) {
    if (map == NULL || map->items == NULL) {
        return -1;
    }

    for (int i = 0; i < map->size; i++) {
        if (map->items[i] == 0) {
            map->items[i] = object;
            return i;
        }
    }

    return -1;
}

// Informa o objeto registrado no ID indicado do mapa.
// Retorno: ponteiro para o objeto ou NULL (erro)
void *map_get(struct map_t *map, int id) {
    if (map == NULL || map->items == NULL) {
        return NULL;
    }
    if (map->items[id] == 0) {
        return NULL;
    }
    return map->items[id];
}

// Libera um ID do mapa e devolve o objeto associado.
// Retorno: ponteiro para o objeto ou NULL (erro)
void *map_del(struct map_t *map, int id) {
    if (map == NULL || map->items == NULL) {
        return NULL;
    }

    if (map->items[id] == 0) {
        return NULL;
    }
    void* obj = map->items[id];
    map->items[id] = 0;
    return obj;
}

// Informa o número de objetos registrados no mapa.
// Retorno: número de objetos registrados ou -1 (erro)
int map_items(struct map_t *map) {
    if (map == NULL || map->items == NULL) {
        return -1;
    }

    unsigned int counter = 0;
    for (int i = 0; i < map->size; i++) {
        if (map->items[i] != 0) {
            counter++;
        }
    }

    return counter;
}

// Informa o número de objetos que o mapa pode registrar.
// Retorno: número de objetos ou -1 (erro)
int map_size(struct map_t *map) {
    if (map == NULL || map->items == NULL) {
        return -1;
    }
    return map->size;
}


void map_print(char *name, struct map_t *map) {

    if (map == NULL) {
        printf("%s: undef\n", name);
        return;
    }

    int count = 0;

    printf("%s: [ ", name);

    for (unsigned int i = 0; i < map->size; i++) {
        if (map->items[i] != NULL) {
            printf("* ");
            count++;
        } else {
            printf("- ");
        }
    }

    printf("] (%d/%u)\n", count, map->size);
}