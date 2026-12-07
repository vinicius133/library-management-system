#ifndef UTILS_H     //se utils_h ainda não existe
#define UTILS_H     // cria utils_h na memória pra registrar que leu

//funções de utilidade geral para o projeto
void limpar_buffer(void);       //limpa o buffer automaticamente
void ler_string(char *destino, int tamanho);
void limpar_espacos(char *str);
int ler_inteiro(void);
void pausar_tela(void);
void limpar_tela(void);

#endif