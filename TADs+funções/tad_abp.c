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
#include "tad_abp.h"

int n_nodos = 0, nComparacoes_abp = 0, contTempo_abp = 0;

nodo_abp* cria_abp (void)
{
    return NULL;
}



nodo_abp* insereNodo_abp (nodo_abp* a, infoNodo inserido)
{
    if (a == NULL)
    {
        a = (nodo_abp*)malloc (sizeof(nodo_abp));

        if (a == NULL)
            return NULL;                                        // Erro de memória!

        n_nodos++;                                              // Variável global

        // Se não deu erro:
        strcpy (a->info_abp.nome_jogo, inserido.nome_jogo);                   // Atribui o nome do argumento da função para o struct
        a->info_abp.tempo_jogo = inserido.tempo_jogo;
        a->esq = NULL;
        a->dir = NULL;
        return a;
    }

    // Se o nodo analisado ainda é interno (não é NULL)
    if (_stricmp (inserido.nome_jogo, a->info_abp.nome_jogo) < 0)             // Função para comparar os nomes de acordo com ordem alfabética, sem diferenciar maiúsculas e minúsculas
    {
        a->esq = insereNodo_abp (a->esq, inserido);        // Esquerda corresponde a anterior na ordem alfabética
    }
    else
    {
        a->dir = insereNodo_abp (a->dir, inserido);        // Direita corresponde a posterior na ordem alfabética
    }
    return a;
}



nodo_abp* consulta_abp (nodo_abp* a, char pesquisa[])
{
    int comparacao;

    comparacao = strcmp (pesquisa, a->info_abp.nome_jogo);               // Chama a função apenas uma vez, ao invés de a cada comparação (se os nomes são iguais e depois se é maior ou menor)
    nComparacoes_abp++;                                            // Variável global

    if (a == NULL || comparacao == 0)                           // Se achou o nome, sucesso
    {
        return a;
        contTempo_abp += a->info_abp.tempo_jogo;                            // Variável global
    }

    if (comparacao < 0)
        return consulta_abp (a->esq, pesquisa);                 // Esquerda corresponde a anterior na ordem alfabética

    else
        return consulta_abp (a->dir, pesquisa);                 // Direita corresponde a posterior na ordem alfabética
}



int altura_abp (nodo_abp* a)
{
    int h_esq, h_dir;                                           // Cada nodo tem as alturas relativas à suas duas sub-árvores

    if (a == NULL)
        return 0;                                               // A altura de um nodo vazio é igual a 0
    else
    {
        h_esq = altura_abp (a->esq);
        h_dir = altura_abp (a->dir);

        if (h_esq > h_dir)                                      // A altura do nodo é a maior entre as duas relativas
            return (1 + h_esq);
        else
            return (1 + h_dir);
    }
}
