#ifndef ARQUIVO_H   //se arquivo_h não existe na memória
#define ARQUIVO_H   //cria ele
#include "vetor.h"      //inclue o vetor.h pra poder citar a struct vetorlivros

#define TXT "data/livros.txt"       //seta TXT como um alias para o caminho pro arquivo de texto
#define BIN "data/livros.dat"         //seta BIN como um alias para o caminho pro arquivo binário
#define CSV "data/relatorio.csv"        //seta csv pro arquivo de relatório assim como feito acima
#define USERS "data/usuarios.dat"       //seta users assim como feito nas de cima

//salvar e carregar de arquivo de texto 
int salvar_texto(const VetorLivros *v);     //salva a biblioteca no livros.txt no modelo id;titulo;autor;ano;categoria\n
int carregar_texto(VetorLivros *v);     //carrega os livros do livros.txt pra memória separando por tokens

//salvar e carregar de arquivo binario 
int salvar_binario(const VetorLivros *v);       //salva os livros da memória pro livros.dat em binário
int carregar_binario(VetorLivros *v);       // carrega os arquivos do livros.dat direto pra biblioteca da memória

//salvar relatório em csv 
int relatorio_csv(const VetorLivros *v);        //cria um relatório em csv dizendo quantidade total de livros, por categoria, mais antigo e mais recente e acervo completo


//autenticação de usuário 
typedef struct {
    char login[50];
    char senha[50];
} Usuario;      //cria uma struct para o usuario contendo o login e a senha

int autenticar_usuario(void);       //libera o programa apenas se o usuario for autenticado

#endif
