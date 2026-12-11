//Módulo: livro.h
//- Define a estrutura Livro e as operações de criação, comparação e consulta do acervo

//Define o livro.h caso ela ainda não tenha sido definida
#ifndef LIVRO_H
#define LIVRO_H 

// Struct base com os dados de cada livro
typedef struct {
    int id;
    char titulo[100];
    char autor[100];
    int ano;
    char categoria[50];
} Livro;


// Declaração antecipada para não precisar incluir o vetor.h onde esta o VetorLivros 
// - o que causaria inclusão circular 
struct VetorLivros;

// Cria e devolve uma struct Livro já preenchida com segurança 
// - devido ao uso de ponteiros para dados constantes - const
Livro criar_livros(int id, const char *titulo, const char *autor, int ano, const char *categoria);

// Compara dois textos ignorando maiúsculas, minúsculas e acentos UTF-8
// - pra usar na ordenação alfabética e na busca
int comparar_texto_ci(const char *s1, const char *s2);

// Impressão e busca por ID 
//  - Usei "const" para evitar gravar dados no vetor pois ele vai apenar ler o vetor
void imprimir_livro(Livro l);
int buscar_por_id(const struct VetorLivros *v, int id);

// Listagem geral e buscas por texto 
//  - também usei const so pra leitura

void listar_livros(const struct VetorLivros *v);
void buscar_por_titulo(const struct VetorLivros *v, const char *titulo);
void buscar_por_autor(const struct VetorLivros *v, const char *autor);
void buscar_por_categoria(const struct VetorLivros *v, const char *categoria);

// Relatórios do acervo 
//  - total, mais antigo/recente e contagem por categoria
void gerar_relatorios(const struct VetorLivros *v);

#endif