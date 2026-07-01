#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "tad_abp.c"
#include "tad_avl.c"

int COMP_AVL = 0, COMP_ABP = 0, NUM_NODOS_AVL = 0, NUM_NODOS_ABP = 0; //variaveis globais que serao impressas no arquivo de saida

void converte_minusculo(char *s) {  //funcao auxiliar
    for (int i = 0; s[i]; i++) {
        s[i] = tolower((unsigned char)s[i]);
    }
}

int main(int argc, char *argv[]) {

    if (argc != 4) {
        printf("Uso esperado:\n ./estimador <arquivo_csv> <lista_jogos> <arquivo_saida>\n");
        return 1;
    }

    float totalABP = 0.0f, totalAVL = 0.0f;
    int rotacoesAVL = 0, rotacoesABP = 0, ok_flag = 0;
    char linha[150];
    infoNodo nodo_atual;

    FILE *dataset = fopen(argv[1], "r");
    if (!dataset) {
        printf("Erro ao abrir %s\n", argv[1]);
        return 1;
    }

    FILE *listajog = fopen(argv[2], "r");
    if (!listajog) {
        printf("Erro ao abrir %s\n", argv[2]);
        return 1;
    }

    FILE *saida = fopen(argv[3], "w");
    if (!saida) {
        printf("Erro ao criar %s\n", argv[3]);
        return 1;
    }

    nodo_abp *abp = cria_abp();
    nodo_avl *avl = cria_avl();

    while (fgets(linha, sizeof(linha), dataset) != NULL) { //percorre todo o arquivo csv

        char *nome = strtok(linha, ",");    //extrai informacoes divididas pela virgula
        char *tempo = strtok(NULL, ",");

        if (nome && tempo) {
            converte_minusculo(nome); //para padronizar nas comparacoes

            strcpy(nodo_atual.nome_jogo, nome); //armazena nome (tudo em minusculo) na info do nodo atual
            nodo_atual.tempo_jogo = strtof(tempo, NULL); //converte tempo para float e armazena na info do nodo_atual

            abp = insereNodo_abp(abp, nodo_atual);
            ok_flag = 0;
            avl = insereNodo_avl(avl, nodo_atual, &ok_flag, &rotacoesAVL);
        }
    }

    fclose(dataset);


    while (fgets(linha, sizeof(linha), listajog) != NULL) { //percorre a lista de jogos

        linha[strcspn(linha, "\n")] = '\0';
        converte_minusculo(linha);  //para padronizar nas comparacoes

        totalABP += consulta_abp(abp, linha);   //procura jogo da linha atual na ABP
        totalAVL += consulta_avl(avl, linha);    //procura jogo da linha atual na AVL
    }

    fclose(listajog);

    int alturaABP = altura_abp(abp);
    int alturaAVL = altura_avl(avl);

    if (fabs(totalABP - totalAVL) < 0.0001) //se os tempos forem iguais significa que o processo deu certo
        fprintf(saida, "Tempo total estimado: %.2f horas \n", totalABP);

    fprintf(saida, "\n ======== ESTATÍSTICAS ABP ============\n");
    fprintf(saida, "Número de Nodos: %d\n", NUM_NODOS_ABP);
    fprintf(saida, "Altura: %d\n", alturaABP);
    fprintf(saida, "Rotações: %d\n", rotacoesABP); // sempre zero
    fprintf(saida, "Comparações: %d\n\n", COMP_ABP);

    fprintf(saida, "======== ESTATÍSTICAS AVL ============\n");
    fprintf(saida, "Número de Nodos: %d\n", NUM_NODOS_AVL);
    fprintf(saida, "Altura: %d\n", alturaAVL);
    fprintf(saida, "Rotações: %d\n", rotacoesAVL);
    fprintf(saida, "Comparações: %d\n", COMP_AVL);

    fclose(saida);

    return 0;
}

