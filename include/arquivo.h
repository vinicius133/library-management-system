#ifndef ARQUIVO_H
#define ARQUIVO_H
#include "vetor.h"

#define TXT "data/livros.txt"       //seta TXT como um alias para o caminho pro arquivo de texto
#define BIN "data/livros.dat"         //seta BIN como um alias para o caminho pro arquivo binário
#define CSV "data/relatorio.csv"
#define USERS "data/usuarios.dat"

// Salvar e carregar de arquivo de texto /////////////////////////////////////////////////////
int salvar_texto(const VetorLivros *v);
int carregar_texto(VetorLivros *v);

// Salvar e carregar de arquivo binário //////////////////////////////////////////////////////
int salvar_binario(const VetorLivros *v);
int carregar_binario(VetorLivros *v);

// Salvar relatório em CSV //////////////////////////////////////////////////////
int relatorio_csv(const VetorLivros *v);


// Autentificação de usuário //////////////////////////////////////////////////////
typedef struct {
    char login[50];
    char senha[50];
} Usuario;

int autenticar_usuario(void);

#endif
