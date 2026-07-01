//"TAD com as definições sobre ABP"

#include "tad_nodo.h"

nodo_abp* cria_abp (void);            // Cria uma árvore vazia

nodo_abp* insereNodo_abp (nodo_abp* a, infoNodo inserido);     // Insere um nodo de acordo com as propriedades de ABP

float consulta_abp (nodo_abp *a, char pesquisa[]);  // Devolve o tempo médio do jogo se encontrado. Se não encontrado, devolve 0.

int altura_abp (nodo_abp* a);             // Calcula a altura (no mínimo 1), de um nodo

