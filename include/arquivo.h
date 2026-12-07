#ifndef ARQUIVO_H   //se arquivo_h não existe na memória
#define ARQUIVO_H   //cria ele
#include "vetor.h"      //inclue o vetor.h pra poder citar a struct vetorlivros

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
} Usuario;      //cria uma struct para o usuario contendo o login e a senha

int autenticar_usuario(void);       //libera o programa apenas se o usuario for autenticado

#endif
