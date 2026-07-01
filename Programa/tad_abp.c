//Definicoes das funcoes/operacoes com ABP"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tad_abp.h"

extern int NUM_NODOS_ABP, COMP_ABP; //variaveis globais

nodo_abp* cria_abp(void) {
    return NULL;
}

nodo_abp* insereNodo_abp(nodo_abp* a, infoNodo inserido) {

    if (a == NULL) {
        a = malloc(sizeof(nodo_abp));
        if (!a) return NULL;    //erro de memoria

        NUM_NODOS_ABP++;

        strcpy(a->info_abp.nome_jogo, inserido.nome_jogo);  //atribui o nome ao novo nodo
        a->info_abp.tempo_jogo = inserido.tempo_jogo;   //atribui o tempo ao novo nodo

        a->esq = NULL;
        a->dir = NULL;
        return a;
    }

    if (strcmp(inserido.nome_jogo, a->info_abp.nome_jogo) < 0)
        a->esq = insereNodo_abp(a->esq, inserido);  // Esquerda corresponde a anterior na ordem alfabetica
    else
        a->dir = insereNodo_abp(a->dir, inserido);  // Direita corresponde a posterior na ordem alfabetica

    return a;
}

float consulta_abp(nodo_abp *a, char pesquisa[]) {

    if (a == NULL)
        return 0.0f;

    COMP_ABP++;     //variavel global

    int cmp = strcmp(pesquisa, a->info_abp.nome_jogo);

    if (cmp == 0)
        return a->info_abp.tempo_jogo;

    if (cmp < 0)
        return consulta_abp(a->esq, pesquisa);
    else
        return consulta_abp(a->dir, pesquisa);
}

int altura_abp(nodo_abp *a) {
    int altEsq, altDir;

    if (a == NULL) { // arvore vazia
        return -1;
    }

    altEsq = altura_abp(a->esq);
    altDir = altura_abp(a->dir);

    if (altEsq > altDir) {
        return altEsq + 1;
    } else {
        return altDir + 1;
    }
}
