//"Definição das funções/operações com AVL"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tad_avl.h"

extern int NUM_NODOS_AVL, COMP_AVL; //variaveis globais

nodo_avl* cria_avl(void) {
    return NULL;
}

nodo_avl* rotacao_direita(nodo_avl* p) {
    nodo_avl *u = p->esq;
    p->esq = u->dir;
    u->dir = p;
    p->FB = 0;
    return u;
}

nodo_avl* rotacao_esquerda(nodo_avl* p) {
    nodo_avl *z = p->dir;
    p->dir = z->esq;
    z->esq = p;
    p->FB = 0;
    return z;
}

nodo_avl* rotacao_dupla_direita(nodo_avl* p) {
    nodo_avl *u = p->esq;
    nodo_avl *v = u->dir;
    u->dir = v->esq;
    v->esq = u;
    p->esq = v->dir;
    v->dir = p;
    if (v->FB == 1) p->FB = -1;
    else p->FB = 0;
    if (v->FB == -1) u->FB = 1;
    else u->FB = 0;
    return v;
}

nodo_avl* rotacao_dupla_esquerda(nodo_avl *p) {
    nodo_avl *z = p->dir;
    nodo_avl *y = z->esq;

    z->esq = y->dir;
    y->dir = z;
    p->dir = y->esq;
    y->esq = p;

    if (y->FB == -1) p->FB = 1;
    else p->FB = 0;
    if (y->FB == 1) z->FB = -1;
    else z->FB = 0;
    return y;
}

nodo_avl* Caso1(nodo_avl *a, int *ok) {
    if (a->esq->FB == 1) a = rotacao_direita(a);
    else a = rotacao_dupla_direita(a);
    a->FB = 0;
    if (ok) *ok = 0;
    return a;
}

nodo_avl* Caso2(nodo_avl *a, int *ok) {
    if (a->dir->FB == -1) a = rotacao_esquerda(a);
    else a = rotacao_dupla_esquerda(a);
    a->FB = 0;
    if (ok) *ok = 0;
    return a;
}

nodo_avl* insereNodo_avl(nodo_avl *a, infoNodo inserido, int *ok, int *rotacoes) {

    if (a == NULL) {
        a = malloc(sizeof(nodo_avl));
        if (!a) return NULL;  //erro de memoria

        NUM_NODOS_AVL++;

        // Atribuicao do nomee tempo do argumento da função para o struct:
        strncpy(a->info_avl.nome_jogo, inserido.nome_jogo, TAMMAX-1);
        a->info_avl.nome_jogo[TAMMAX-1] = '\0';
        a->info_avl.tempo_jogo = inserido.tempo_jogo;

        a->esq = a->dir = NULL;
        a->FB = 0;
        if (ok) *ok = 1;
        return a;
    }

    int cmp = strcmp(inserido.nome_jogo, a->info_avl.nome_jogo);
    if (cmp < 0) {
        a->esq = insereNodo_avl(a->esq, inserido, ok, rotacoes);
        if (ok && *ok) {
            switch (a->FB) {
                case -1: a->FB = 0;
                if (ok) *ok = 0;
                break;
                case 0:
                a->FB = 1;
                break;
                case 1:
                a = Caso1(a, ok);
                if (rotacoes) (*rotacoes)++;
                break;
            }
        }
    }
    else if (cmp > 0) { a->dir = insereNodo_avl(a->dir, inserido, ok, rotacoes);
        if (ok && *ok) {
            switch (a->FB) {
                case 1: a->FB = 0;
                if (ok) *ok = 0;
                break;
                case 0: a->FB = -1;
                break;
                case -1: a = Caso2(a, ok);
                if (rotacoes) (*rotacoes)++;
                break;
            }
        }
    }
    else {
        a->info_avl.tempo_jogo = inserido.tempo_jogo;
        if (ok) *ok = 0;
    }
    return a;
}



float consulta_avl(nodo_avl *a, char pesquisa[]) {

    if (a == NULL)
        return 0.0f;    //se nao encontra o jogo na arvore, retorna 0 como tempo

    COMP_AVL++;     // variavel global

    int cmp = strcmp(pesquisa, a->info_avl.nome_jogo);

    if (cmp == 0)
        return a->info_avl.tempo_jogo;

    if (cmp < 0)
        return consulta_avl(a->esq, pesquisa);
    else
        return consulta_avl(a->dir, pesquisa);
}

int altura_avl(nodo_avl *a) {
    int altEsq, altDir;     // Cada nodo tem as alturas relativas à suas duas sub-árvores

    if (a == NULL) { //arvore vazia
        return -1;
    }

    altEsq = altura_avl(a->esq);
    altDir = altura_avl(a->dir);

    if (altEsq > altDir) {       // A altura do nodo é a maior entre as duas relativas
        return altEsq + 1;
    } else {
        return altDir + 1;
    }
}
