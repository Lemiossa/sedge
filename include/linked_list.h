#ifndef LINKED_LIST_H
#define LINKED_LIST_H
#include <types.h>

typedef struct linked_list_node linked_list_node_t;
typedef struct linked_list linked_list_t;

struct linked_list_node {
	linked_list_node_t *prev;
	linked_list_node_t *next;
	linked_list_t *q;
};

struct linked_list {
	linked_list_node_t head; // Sentinela
							 // head.prev = final
							 // head.next = inicio
	size_t size;
};

// Inicializa uma lista
void linked_list_init(linked_list_t *q);
// Adiciona um no após outro da lista.
// Se o primeiro nó for nulo, coloca na primeira posição da lista
void linked_list_add(linked_list_t *q, linked_list_node_t *n1,
					 linked_list_node_t *n2);
// Retorna diferente de zero se a lista estiver vazia.
int linked_list_empty(linked_list_t *q);
// Remove um no especifico da lista.
void linked_list_remove(linked_list_node_t *node);
// Retorna o ponteiro para um elemento específo da lista sem remover
linked_list_node_t *linked_list_get(linked_list_t *q, size_t index);
// Retorna o tamanho da lista
size_t linked_list_size(linked_list_t *q);

#endif // LINKED_LIST_H
