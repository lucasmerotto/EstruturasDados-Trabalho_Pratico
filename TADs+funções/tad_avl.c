/*
Lucas Lemos Merotto
Izadora Candotti
Estruturas de Dados - INF01203
Trabalho final

"Definição das funções/operações com ABP"
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tad_avl.h"

int nComparacoes_avl = 0, contTempo_avl = 0;

nodo_avl* cria_avl (void)
{
    return NULL;
}



nodo_avl* rotacao_direita (nodo_avl* p)
{
    nodo_avl *u;

    u = p->esq;
    p->esq = u->dir;
    u->dir = p;
    p->FB = 0;
    p = u;

    return p;
}

nodo_avl* rotacao_esquerda (nodo_avl* p)
{
    nodo_avl *z;

    z = p->dir;
    p->dir = z->esq;
    z->esq = p;
    p->FB = 0;
    p = z;

    return p;
}

nodo_avl* rotacao_dupla_direita (nodo_avl* p)
{
    nodo_avl *u, *v;

    u = p->esq;
    v = u->dir;
    u->dir = v->esq;
    v->esq = u;
    p->esq = v->dir;
    v->dir = p;

    if (v->FB == 1)
        p->FB = -1;
    else p->FB = 0;

    if (v->FB == -1)
        u->FB = 1;
    else u->FB = 0;

    p = v;
    return p;
}

nodo_avl* rotacao_dupla_esquerda (nodo_avl *p)
{
    nodo_avl *z, *y;

    z = p->dir;
    y = z->esq;
    z->esq = y->dir;
    y->dir = z;
    p->dir = y->esq;
    y->esq = p;

    if (y->FB == -1)
        p->FB = 1;
    else p->FB = 0;

    if (y->FB == 1)
        z->FB = -1;
    else z->FB = 0;

    p = y;
    return p;
}

nodo_avl* insereNodo_avl (nodo_avl *a, infoNodo inserido, int *ok)
{

    if (a == NULL)
    {
        a = (nodo_avl*)malloc (sizeof(nodo_avl));

        if (a == NULL)
            return NULL;    // Erro de memória!

        strcpy (a->info_avl.nome_jogo, inserido.nome_jogo);
        a->info_avl.tempo_jogo = inserido.tempo_jogo;
        a->esq = NULL;
        a->dir = NULL;
        a->FB = 0;
        *ok = 1;
    }
    else if (_stricmp (inserido.nome_jogo, a->info_avl.nome_jogo) < 0)
    {
        a->esq = insereNodo_avl (a->esq, inserido, ok);
        if (*ok)
        {
            switch (a->FB)
            {
            case -1:
                a->FB = 0;
                *ok = 0;
                break;
            case 0:
                a->FB = 1;
                break;
            case 1:
                a = Caso1 (a, ok);
                break;
            }
        }
    }
    else
    {
        a->dir = insereNodo_avl (a->dir, inserido, ok);
        if (*ok)
        {
            switch (a->FB)
            {
            case 1:
                a->FB = 0;
                *ok = 0;
                break;
            case 0:
                a->FB = -1;
                break;
            case -1:
                a = Caso2 (a, ok);
                break;
            }
        }
    }

    return a;
}

nodo_avl* Caso1 (nodo_avl *a, int *ok)
{
    nodo_avl *z;

    z = a->esq;

    if (z->FB == 1)
        a = rotacao_direita (a);
    else
        a = rotacao_dupla_direita (a);

    a->FB = 0;
    *ok = 0;

    return a;
}

nodo_avl* Caso2 (nodo_avl *a, int *ok)
{
    nodo_avl *z;

    z = a->dir;

    if (z->FB == -1)
        a = rotacao_esquerda (a);
    else
        a = rotacao_dupla_esquerda (a);

    a->FB = 0;
    *ok = 0;

    return a;
}



nodo_avl* consulta_avl (nodo_avl* a, char pesquisa[])
{
    int comparacao;

    comparacao = strcmp (pesquisa, a->info_avl.nome_jogo);               // Chama a função apenas uma vez, ao invés de a cada comparação (se os nomes são iguais e depois se é maior ou menor)
    nComparacoes_avl++;                                         // Variável global

    if (a == NULL || comparacao == 0)                           // Se achou o nome, sucesso
    {
        return a;
        contTempo_avl += a->info_avl.tempo_jogo;                         // Variável global
    }

    if (comparacao < 0)
        return consulta_avl (a->esq, pesquisa);                 // Esquerda corresponde a anterior na ordem alfabética

    else
        return consulta_avl (a->dir, pesquisa);                 // Direita corresponde a posterior na ordem alfabética
}



int altura_avl (nodo_avl* a)
{
    int h_esq, h_dir;                                           // Cada nodo tem as alturas relativas à suas duas sub-árvores

    if (a == NULL)
        return 0;                                               // A altura de um nodo vazio é igual a 0
    else
    {
        h_esq = altura_avl (a->esq);
        h_dir = altura_avl (a->dir);

        if (h_esq > h_dir)                                      // A altura do nodo é a maior entre as duas relativas
            return (1 + h_esq);
        else
            return (1 + h_dir);
    }
}
