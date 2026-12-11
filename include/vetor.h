#ifndef VETOR_H
#define VETOR_H

#include "livro.h"

// Struct de controle do vetor dinâmico aponta pra Heap junto com a qtd atual e limite
typedef struct VetorLivros {
    Livro *livros; // ponteiro pro array dinâmico, já que o total de livros cresce em execução
    int tamanho;
    int capacidade;
} VetorLivros;

// Inicializa a memória do vetor usando o malloc e libera ao encerrar o programa com o free
void inicializar(VetorLivros *v, int capacidade_inicial);
void liberar(VetorLivros *v);

// Operações que alteram a estrutura do vetor 
//  - inserção com realloc e remoção com deslocamento
int cadastrar_livro(VetorLivros *v, Livro l);
int remover_livro(VetorLivros *v, int id);

// Ordenação recursiva usando Merge Sort
// - ordenar por título de A a Z
// - ordenar por ano em forma crsscente
void ordenar_livros(VetorLivros *v, int criterio);

#endif