/*
Lucas Lemos Merotto
Izadora Candotti
Estruturas de Dados - INF01203
Trabalho final

"TAD com as definições e operações sobre AVL"
*/

#include "tad_nodo.h"

nodo_avl* cria_avl (void);                                    // Cria uma árvore vazia

nodo_avl* rotacao_direita(nodo_avl* p);                       // Quando FB do nodo > 1 e FB do filho esquerdo > 0

nodo_avl* rotacao_esquerda(nodo_avl* p);                      // Quando FB do nodo < -1 e FB do filho direito < 0

nodo_avl* rotacao_dupla_direita (nodo_avl* p);                // Quando FB do nodo > 1 e FB do filho esquerdo < 0

nodo_avl* rotacao_dupla_esquerda (nodo_avl* p);               // Quando FB do nodo < -1 e FB do filho direito > 0

nodo_avl* insereNodo_avl (nodo_avl *a, infoNodo inserido, int *ok);  // Insere um nodo de acordo com as propriedades de ABP

nodo_avl* Caso1 (nodo_avl *a, int *ok);

nodo_avl* Caso2 (nodo_avl *a, int *ok);

nodo_avl* consulta_avl (nodo_avl* a, char pesquisa[]);        // Versão recursiva, para achar o nome do jogo pesquisado e incrementar o tempo de jogo

int altura_avl (nodo_avl* a);                               // Calcula a altura (no mínimo 1), de um nodo
