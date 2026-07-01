/*
Lucas Lemos Merotto
Izadora Candotti
Estruturas de Dados - INF01203
Trabalho final

"TAD com as definições do tipo"
*/

#ifndef TIPOS_H
#define TIPOS_H
#define TAMMAX 100

typedef struct{
    char nome_jogo[TAMMAX];
    float tempo_jogo;
}infoNodo;



struct temp_nodo1
{
    infoNodo info_abp;
    struct temp_nodo1 *esq;         // Sub-árvore esquerda
    struct temp_nodo1 *dir;         // Sub-árvore direita
};
typedef struct temp_nodo1 nodo_abp; // Definição do nodo ABP



struct temp_nodo2
{
    infoNodo info_avl;
    int FB;                         // Fator de balanceamento do nodo = altura relativa à esquerda - direita
    struct temp_nodo2 *esq;
    struct temp_nodo2 *dir;
};
typedef struct temp_nodo2 nodo_avl; // Definição do nodo AVL

#endif
