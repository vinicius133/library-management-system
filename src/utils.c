//includes necessarios pras funções funcionarem
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "utils.h"

void limpar_buffer(void){
    int c;      //usa int pra conseguir ver o EOF tambem
    while ((c = getchar()) != '\n' && c != EOF);        //descarta caracter por caracteres do buffer até encontrar um enter ou o fim
}                                                       //so do getchar ler os caracteres já limpa eles do buffer

void limpar_espacos(char *str){
    if (str == 0){
        return;
    }       //se o ponteiro for nulo ele sai da função pra evitar erro de acesso

    char copia[512];        //buffer temporário para guardar uma cópia da string pq o strtok muda a string original
    strncpy(copia, str, sizeof(copia) - 1);     //copia o texto da string origial pra copia limitando a 511 caracteres pra nao estourar o copia
    copia[sizeof(copia) - 1] = '\0';        //coloca o nulo no final pra garantir

    str[0] = '\0';      //zera a string original para reconstruir ela limpa

    char *palavra = strtok(copia, " \t");    //corta a frase ignorando espaço e tab e guarda o endereço da primeira letra em palavra, se tiver só espaço ou tab ou chegar no fim retorna null
    while (palavra != NULL) {       //equanto ainda tiver palavras pra cortar
        if (str[0] != '\0') {      //checa se a string não é vazia se for passa direto e pra nao botar espaço no inicio da string, se não for:
            strcat(str, " ");       // cola um espaço antes da próxima palavra
        }
        strcat(str, palavra);           // cola a palavra limpa na str
        palavra = strtok(NULL, " \t");      // pega a próxima palavra usando null pra nao começar do zero da string e sim de onde parou, quando pegar todas retorna null e para o while
    }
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
        } else {
            exit(0); //se fgets retornou null encerra o programa
        }
    }
}


int ler_inteiro(void) {
    int valor;
    while (1) {     //abre um loop sempre verdadeiro que sai só quando chega no return
        if (scanf("%d", &valor) == 1) {     //lê um inteiro e quarda em valor, a função da 1 se ela conseguir ler esse inteiro
            limpar_buffer();        //dps de ler já limpa o buffer
            return valor;       //sai da função e retorna o valor lido
        }
        limpar_buffer();        // se nao conseguiu ler o inteiro ele limpa o buffer e avisa
        printf("Entrada inválida! Digite apenas números inteiros: ");
    }
}

void pausar_tela(void) {
    printf("\n ▸ Pressione Enter para continuar...");
    limpar_buffer();    // aproveita a função, como ao chegar aqui o buffer já tá limpo sempre o getchar fica esperando algo ser digitado
}

void limpar_tela(void) {
    #ifdef _WIN32       //se o sistema for um windows
        system("cls");      //usa o cls já que clear nao pega no windows
    #else
        system("clear");        //se não for windows usa clear
    #endif
}