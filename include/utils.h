#ifndef UTILS_H     //se utils_h ainda não existe
#define UTILS_H     // cria utils_h na memória pra registrar que leu

//funções de utilidade geral para o projeto
void limpar_buffer(void);       //limpa o buffer automaticamente
void ler_string(char *destino, int tamanho);        // le uma string já limpando buffer, 
void limpar_espacos(char *str);     //limpa todos os espaços e tabs da string usando strtok
int ler_inteiro(void);      //lê apenas numeros inteiros e limpa buffer
void pausar_tela(void);     // usa o limpar_buffer pra pausar pq como o buffer está limpo o getchar fica esperando o enter pra sair
void limpar_tela(void);     //usa cls se for windows e clear se não for pra limpar o terminal antes de aparecer a nova tela

#endif