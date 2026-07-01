/*
Lucas Lemos Merotto
Izadora Candotti
Estruturas de Dados - INF01203
Trabalho final

"TAD com as definições e operações sobre ABP"
*/

#include "tad_nodo.h"

nodo_abp* cria_abp (void);                                                              // Cria uma ABP vazia

nodo_abp* insereNodo_abp (nodo_abp* a, infoNodo inserido);     // Insere um nodo de acordo com as propriedades de ABP

nodo_abp* consulta_abp (nodo_abp* a, char pesquisa[]);                                  // Versão recursiva, para achar o nome do jogo pesquisado e incrementar o tempo de jogo

int altura_abp (nodo_abp* a);                                                           // Calcula a altura (no mínimo 1), de um nodo
