#include <stdio.h>  
#include <stdlib.h> // malloc, realloc, free e exit
#include "vetor.h"

// Aloca o vetor inicial na memória Heap
void inicializar(VetorLivros *v, int capacidade_inicial) {
    v->livros = (Livro *)malloc(capacidade_inicial * sizeof(Livro));

    if (v->livros == NULL) {
        perror("Erro ao alocar memória");
        exit(EXIT_FAILURE); // encerra se faltar memória
    }

    v->tamanho = 0;
    v->capacidade = capacidade_inicial;
}

// Libera a memória alocada na Heap e zera os campos
void liberar(VetorLivros *v) {
    free(v->livros);
    v->livros = NULL; // evita ponteiro apontando para memória já liberada
    v->tamanho = 0;
    v->capacidade = 0;
}

// Insere um livro no final do vetor e dobra a capacidade se encher
int cadastrar_livro(VetorLivros *v, Livro l) {
    // Bloqueia ID duplicado
    if (buscar_por_id(v, l.id) != -1) {
        printf("Erro: Já existe um livro cadastrado com o ID %d.\n", l.id);
        return 0;
    }

    // Dobra a capacidade se atingiu o limite atual
    if (v->tamanho == v->capacidade) {
        int nova_capacidade = v->capacidade * 2;
        // Usa ponteiro auxiliar para não perder os dados se o realloc falhar
        Livro *temp = (Livro *)realloc(v->livros, nova_capacidade * sizeof(Livro));

        if (temp == NULL) {
            perror("Erro ao realocar memória");
            return 0;
        }

        v->livros = temp;
        v->capacidade = nova_capacidade;
    }

    v->livros[v->tamanho] = l;
    v->tamanho++;
    return 1;
}

// Remove um livro pelo ID e desloca os seguintes para não deixar espaço vazio
int remover_livro(VetorLivros *v, int id) {
    int index = buscar_por_id(v, id);

    if (index == -1) {
        return 0; // ID não encontrado
    }

    // Puxa os elementos à direita uma posição para a esquerda
    for (int i = index; i < v->tamanho - 1; i++) {
        v->livros[i] = v->livros[i + 1];
    }

    v->tamanho--;
    return 1;
}

// Intercala duas metades já ordenadas de volta no vetor principal
static void merge(Livro *arr, int esq, int meio, int dir, int criterio) {
    int n1 = meio - esq + 1;
    int n2 = dir - meio;

    // Vetores auxiliares temporários na Heap
    Livro *E = (Livro *)malloc(n1 * sizeof(Livro));
    Livro *D = (Livro *)malloc(n2 * sizeof(Livro));

    if (E == NULL || D == NULL) {
        perror("Erro ao alocar memória no merge sort");
        free(E);
        free(D);
        return;
    }

    // Copia cada metade para seu vetor auxiliar
    for (int i = 0; i < n1; i++) E[i] = arr[esq + i];
    for (int j = 0; j < n2; j++) D[j] = arr[meio + 1 + j];

    int i = 0, j = 0, k = esq;

    // Compara os elementos das duas metades e insere o menor em 'arr'
    while (i < n1 && j < n2) {
        int esquerda_vem_primeiro = 0;

        if (criterio == 1) {
            // Ordena por título (A-Z) ignorando caixa e acentos
            if (comparar_texto_ci(E[i].titulo, D[j].titulo) <= 0) {
                esquerda_vem_primeiro = 1;
            }
        } else {
            // Ordena por ano (crescente)
            if (E[i].ano <= D[j].ano) {
                esquerda_vem_primeiro = 1;
            }
        }

        if (esquerda_vem_primeiro) {
            arr[k] = E[i];
            i++;
        } else {
            arr[k] = D[j];
            j++;
        }
        k++;
    }

    // Copia eventuais elementos restantes de E ou D
    while (i < n1) {
        arr[k] = E[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = D[j];
        j++;
        k++;
    }

    free(E);
    free(D);
}

// Divide o vetor recursivamente ao meio até sobrar 1 elemento por bloco
static void merge_sort_rec(Livro *arr, int esq, int dir, int criterio) {
    if (esq < dir) {
        int meio = esq + (dir - esq) / 2;

        merge_sort_rec(arr, esq, meio, criterio);
        merge_sort_rec(arr, meio + 1, dir, criterio);

        merge(arr, esq, meio, dir, criterio);
    }
}

// Ponto de entrada público para ordenar o vetor
void ordenar_livros(VetorLivros *v, int criterio) {
    if (v->tamanho > 1) {
        merge_sort_rec(v->livros, 0, v->tamanho - 1, criterio);
    }
}