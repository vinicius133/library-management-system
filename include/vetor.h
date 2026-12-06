#ifndef VETOR_H
#define VETOR_H

#include "livro.h"

// Struct de controle do vetor dinâmico (guarda o ponteiro na Heap, qtd atual e limite)
typedef struct VetorLivros {
    Livro *livros; // ponteiro pro array dinâmico, já que o total de livros cresce em execução
    int tamanho;
    int capacidade;
} VetorLivros;

// Inicializa a memória do vetor (malloc) e libera ao encerrar o programa (free)
void inicializar(VetorLivros *v, int capacidade_inicial);
void liberar(VetorLivros *v);

// Operações que alteram a estrutura do vetor (inserção com realloc e remoção com deslocamento)
int cadastrar_livro(VetorLivros *v, Livro l);
int remover_livro(VetorLivros *v, int id);

// Ordenação recursiva usando Merge Sort
// criterio: 1 = ordenar por título (A-Z) | 2 = ordenar por ano (crescente)
void ordenar_livros(VetorLivros *v, int criterio);

#endif