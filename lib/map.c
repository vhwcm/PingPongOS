// PingPongOS - PingPong Operating System
// © Prof. Carlos A. Maziero, DINF UFPR
// Versão 2.1 -- 06/2026
#include "map.h"
#include <stdlib.h>
#include <stdio.h>

// Implementação do TAD Mapa de objetos

struct map_t {
    unsigned int size;
    void **items;
    unsigned int next;
};

struct map_t *map_create(int size) {
    if (size < 0) {
        return NULL;
    }

    struct map_t *map = malloc(sizeof(struct map_t));
    if (map == NULL) {
        return NULL;
    }

    map->size = size;
    map->next = 0;
    map->items = calloc(size, sizeof(void *));
    if (map->items == NULL) {
        free(map);
        return NULL;
    }

    return map;
}

int map_destroy(struct map_t *map) {
    if (map == NULL) {
        return ERROR;
    }

    free(map->items);
    free(map);

    return NOERROR;
}

int map_put(struct map_t *map, void *object) {
    if (map == NULL || map->items == NULL) {
        return ERROR;
    }

    // busca um ID livre a partir do último alocado (comportamento circular)
    for (unsigned int n = 0; n < map->size; n++) {
        unsigned int i = (map->next + n) % map->size;
        if (map->items[i] == NULL) {
            map->items[i] = object;
            map->next = (i + 1) % map->size;
            return i;
        }
    }

    return ERROR;
}

void *map_get(struct map_t *map, int id) {
    if (map == NULL || map->items == NULL) {
        return NULL;
    }

    if (id < 0 || (unsigned int) id >= map->size) {
        return NULL;
    }

    return map->items[id];
}

void *map_del(struct map_t *map, int id) {
    if (map == NULL || map->items == NULL) {
        return NULL;
    }

    if (id < 0 || (unsigned int) id >= map->size) {
        return NULL;
    }

    void *obj = map->items[id];
    if (obj == NULL) {
        return NULL;
    }

    map->items[id] = NULL;
    return obj;
}

int map_items(struct map_t *map) {
    if (map == NULL || map->items == NULL) {
        return ERROR;
    }

    int counter = 0;
    for (unsigned int i = 0; i < map->size; i++) {
        if (map->items[i] != NULL) {
            counter++;
        }
    }

    return counter;
}

int map_size(struct map_t *map) {
    if (map == NULL || map->items == NULL) {
        return ERROR;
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
