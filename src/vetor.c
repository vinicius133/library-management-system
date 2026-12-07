#include <stdio.h>
#include <stdlib.h>
#include "vetor.h"

// Prepara o vetor alocando o bloco inicial de memória na Heap
void inicializar(VetorLivros *v, int capacidade_inicial) {
    v->livros = (Livro *)malloc(capacidade_inicial * sizeof(Livro));

    // Se o malloc devolver NULL, faltou memória no sistema
    if (v->livros == NULL) {
        perror("Erro ao alocar memória");
        exit(EXIT_FAILURE); // encerra com segurança pra não usar ponteiro nulo
    }

    v->tamanho = 0;
    v->capacidade = capacidade_inicial;
}

// Devolve a memória alocada pro sistema operacional e zera os campos
void liberar(VetorLivros *v) {
    free(v->livros);
    v->livros = NULL; // evita ponteiro solto (dangling pointer) apontando pra memória já liberada
    v->tamanho = 0;
    v->capacidade = 0;
}

// Adiciona um novo livro ao vetor e dobra a capacidade com realloc se estiver cheio
int cadastrar_livro(VetorLivros *v, Livro l) {
    // Impede cadastro de ID repetido
    if (buscar_por_id(v, l.id) != -1) {
        printf("Erro: Já existe um livro cadastrado com o ID %d.\n", l.id);
        return 0; // retorna 0 avisando que não cadastrou
    }

    // Se atingiu o limite, dobra a capacidade pra reduzir chamadas de realloc
    if (v->tamanho == v->capacidade) {
        int nova_capacidade = v->capacidade * 2;

        // Usa ponteiro temporário pra não perder os dados atuais caso o realloc falhe
        Livro *temp = (Livro *)realloc(v->livros, nova_capacidade * sizeof(Livro));

        if (temp == NULL) {
            perror("Erro ao realocar memória");
            return 0;
        }

        v->livros = temp;
        v->capacidade = nova_capacidade;
    }

    // Coloca o livro na próxima posição livre e incrementa o contador
    v->livros[v->tamanho] = l;
    v->tamanho++;

    return 1; // sucesso
}

// Remove um livro pelo ID e puxa os elementos da direita pra esquerda pra não deixar buraco
int remover_livro(VetorLivros *v, int id) {
    int index = buscar_por_id(v, id);

    if (index == -1) {
        return 0; // livro não encontrado
    }

    // Desloca os elementos à direita uma casa pra esquerda fechando o espaço vazio
    for (int i = index; i < v->tamanho - 1; i++) {
        v->livros[i] = v->livros[i + 1];
    }

    v->tamanho--;
    return 1; // sucesso
}

// Junta as duas metades já ordenadas de volta no vetor principal (etapa de conquista do Merge Sort)
static void merge(Livro *arr, int esq, int meio, int dir, int criterio) {
    int n1 = meio - esq + 1; // tamanho da metade esquerda
    int n2 = dir - meio;     // tamanho da metade direita

    // Aloca vetores temporários na Heap pra não sobrescrever os livros durante a comparação
    Livro *E = (Livro *)malloc(n1 * sizeof(Livro));
    Livro *D = (Livro *)malloc(n2 * sizeof(Livro));

    if (E == NULL || D == NULL) {
        perror("Erro ao alocar memória no merge sort");
        free(E);
        free(D);
        return;
    }

    // Copia as duas metades pros vetores temporários
    for (int i = 0; i < n1; i++) E[i] = arr[esq + i];
    for (int j = 0; j < n2; j++) D[j] = arr[meio + 1 + j];

    int i = 0, j = 0, k = esq;

    // Compara um da esquerda com um da direita e joga o menor pro vetor original
    while (i < n1 && j < n2) {
        int esquerda_vem_primeiro = 0;

        if (criterio == 1) {
            // Ordena por título (A-Z) ignorando maiúsculas/minúsculas e acentos
            if (comparar_texto_ci(E[i].titulo, D[j].titulo) <= 0) {
                esquerda_vem_primeiro = 1;
            }
        } else {
            // Ordena por ano (mais antigo pro mais novo)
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

    // Se sobrou algum livro em uma das metades, copia o restante pro final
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

    // Libera os vetores temporários pra não vazar memória
    free(E);
    free(D);
}

// Função recursiva que divide o vetor ao meio até sobrar 1 elemento (etapa de divisão)
static void merge_sort_rec(Livro *arr, int esq, int dir, int criterio) {
    if (esq < dir) {
        int meio = esq + (dir - esq) / 2; // calcula o meio evitando overflow de int

        merge_sort_rec(arr, esq, meio, criterio);     // ordena metade esquerda
        merge_sort_rec(arr, meio + 1, dir, criterio); // ordena metade direita

        merge(arr, esq, meio, dir, criterio);         // mescla as duas metades ordenadas
    }
}

// Função pública chamada pelo main.c pra disparar o Merge Sort
void ordenar_livros(VetorLivros *v, int criterio) {
    if (v->tamanho > 1) {
        merge_sort_rec(v->livros, 0, v->tamanho - 1, criterio);
    }
}