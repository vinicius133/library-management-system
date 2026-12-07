#ifndef LIVRO_H
#define LIVRO_H

// Struct base com os dados obrigatórios de cada livro
typedef struct {
    int id;
    char titulo[100];
    char autor[100];
    int ano;
    char categoria[50];
} Livro;

// Declaração antecipada: avisa que a struct VetorLivros existe no vetor.h
// sem precisar dar #include "vetor.h" aqui (evita inclusão circular)
struct VetorLivros;

// Cria e devolve uma struct Livro já preenchida com segurança
Livro criar_livros(int id, const char *titulo, const char *autor, int ano, const char *categoria);

// Compara dois textos ignorando maiúsculas, minúsculas e acentos UTF-8
int comparar_texto_ci(const char *s1, const char *s2);

// Impressão e busca por ID (usa const porque só lê o vetor, sem alterar nada)
void imprimir_livro(Livro l);
int buscar_por_id(const struct VetorLivros *v, int id);

// Listagem geral e buscas por texto (também somente leitura)
void listar_livros(const struct VetorLivros *v);
void buscar_por_titulo(const struct VetorLivros *v, const char *titulo);
void buscar_por_autor(const struct VetorLivros *v, const char *autor);
void buscar_por_categoria(const struct VetorLivros *v, const char *categoria);

// Relatórios do acervo (total, mais antigo/recente e contagem por categoria)
void gerar_relatorios(const struct VetorLivros *v);

#endif