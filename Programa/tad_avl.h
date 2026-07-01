//TAD com as definições sobre AVL"

#ifndef TAD_AVL_H
#define TAD_AVL_H

#include "tad_nodo.h"

nodo_avl* cria_avl(void);     // Cria uma árvore vazia

static nodo_avl* rotacao_direita(nodo_avl* p);  // Quando FB do nodo > 1 e FB do filho esquerdo > 0

static nodo_avl* rotacao_esquerda(nodo_avl* p); // Quando FB do nodo < -1 e FB do filho direito < 0

static nodo_avl* rotacao_dupla_direita(nodo_avl* p);     // Quando FB do nodo > 1 e FB do filho esquerdo < 0

static nodo_avl* rotacao_dupla_esquerda(nodo_avl *p);   // Quando FB do nodo < -1 e FB do filho direito > 0

static nodo_avl* Caso1(nodo_avl *a, int *ok);   // Insere um nodo de acordo com as propriedades de ABP

static nodo_avl* Caso2(nodo_avl *a, int *ok);

nodo_avl* insereNodo_avl(nodo_avl *a, infoNodo inserido, int *ok, int *rotacoes);

float consulta_avl(nodo_avl *a, char pesquisa[]);   // Versão recursiva, devolve o tempo do jogo encontrado(se nao achar, retorna 0)

int altura_avl(nodo_avl *a);

#endif


