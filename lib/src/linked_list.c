/*
 * linked_list.c
 * Criado por Matheus Leme da Silva
 * */
#include <linked_list.h>
#include <types.h>

// Inicializa uma fila
void linked_list_init(linked_list_t *q) {
	if (!q)
		return;

	q->head.prev = NULL;
	q->head.next = NULL;
	q->size = 0;
}

// Adiciona um nó após outro da lista.
// Se o primeiro nó for nulo, insere no início da lista.
void linked_list_add(linked_list_t *q, linked_list_node_t *n1,
					 linked_list_node_t *n2) {
	if (!q || !n2)
		return;

	linked_list_remove(n2);

	if (!n1)
		n1 = &q->head;

	n2->prev = n1;
	n2->next = n1->next;

	if (n1->next)
		n1->next->prev = n2;

	n1->next = n2;

	if (!n2->next)
		q->head.prev = n2;

	n2->q = q;
	q->size++;
}

// Retorna diferente de zero se a fila estiver vazia.
int linked_list_empty(linked_list_t *q) {
	if (!q)
		return 1;

	return q->head.next == NULL;
}

// Remove um no especifico da fila.
void linked_list_remove(linked_list_node_t *node) {
	if (!node->q || !node)
		return;

	if (node->prev)
		node->prev->next = node->next;
	else
		node->q->head.next = node->next;

	if (node->next)
		node->next->prev = node->prev;
	else
		node->q->head.prev = node->prev;

	node->prev = NULL;
	node->next = NULL;
	node->q->size--;
	node->q = NULL;
}

// Retorna o ponteiro para um elemento específo da fila sem remover
linked_list_node_t *linked_list_get(linked_list_t *q, size_t index) {
	if (!q || index >= linked_list_size(q))
		return NULL;

	linked_list_node_t *node = q->head.next;
	for (size_t i = 0; i < index; i++) {
		if (!node)
			return NULL;
		node = node->next;
	}

	return node;
}

// Retorna o tamanho da fila
size_t linked_list_size(linked_list_t *q) {
	if (!q)
		return 0;

	return q->size;
}
