//includes necessarios pras funções funcionarem
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "utils.h"

void limpar_buffer(void){
    int c;      //usa int pra conseguir ver o EOF tambem
    while ((c = getchar()) != '\n' && c != EOF);        // descarta caracter por caracteres do buffer até encontrar um enter ou o fim
}                                                       //so do getchar ler os caracteres já limpa eles do buffer

void limpar_espacos(char *str){
    if (str == 0) return; // proteção contra ponteiro null

    int i = 0; // índice de leitura
    int j = 0; // índice de escrita
    int espaco_anterior = 1;

    while (str[i] != '\0') {            //percorre toda a string
        if (str[i] == ' ' || str[i] == '\t') {          //checa se a letra é um espaço ou uma tabulação
            if (!espaco_anterior) { 
                str[j++] = ' ';         //se o caracter passado não for um espaço 
                espaco_anterior = 1;
            }
        } else {
            str[j++] = str[i];
            espaco_anterior = 0;
        }
        i++;
    }

    if (j > 0 && str[j - 1] == ' ') {
        j--;
    }

    str[j] = '\0';
}


void ler_string(char *destino, int tamanho) {
    while (1) {     //loop só sai pelo return da função
        if (fgets(destino, tamanho, stdin) != NULL) {       
            if (strchr(destino, '\n') == NULL) {        //checa se tem enter na string
                limpar_buffer();        //se não tiver o usuario extrapolou o tamanho da string por isso limpa o buffer
            } else {        //se tiver enter então o texto está inteiro na string
                destino[strcspn(destino, "\n")] = '\0';     //acha a pos do \n e troca por \0 pra fechar a string
            }

            limpar_espacos(destino);        //limpa espaço e tabs no início ou no fim e espaços duplos.

            if (destino[0] == '\0') {           //bloqueia entrada vazia
                printf("Entrada vazia não permitida! Digite novamente: ");
                continue;       //volta pro inicio do while
            }

            if (strchr(destino, ';') != NULL) {
                printf("Caractere ';' não é permitido! Digite novamente: ");
                continue;
            }

            return; // sai do loop só se não tiver vazio e não tiver ';'
        }
    }
}


int ler_inteiro(void) {
    int valor;
    while (1) {
        if (scanf("%d", &valor) == 1) {
            limpar_buffer();
            return valor;
        }
        limpar_buffer();
        printf("Entrada inválida! Digite apenas números inteiros: ");
    }
}

void pausar_tela(void) {
    printf("\nPressione Enter para continuar...");
    limpar_buffer(); // Reaproveita sua função que já espera até ler um '\n'!
}

void limpar_tela(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}