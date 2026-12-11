#include <stdio.h>
#include <stdlib.h> // para calloc e free no relatório
#include <string.h> // para strncpy, strstr e strcmp
#include <ctype.h>  // para tolower na normalização de texto
#include "livro.h"
#include "vetor.h"

// Função auxiliar que joga qualquer texto pra minúsculo.
// Fiz ela porque o tolower() padrão só lê 1 byte e falha nos acentos UTF-8 (que ocupam 2 bytes).
static void normalizar_utf8_min(const char *src, char *dst, size_t max_len) {
    size_t i = 0; // índice de leitura na string original (src)
    size_t j = 0; // índice de escrita na string em minúsculo (dst)

    // Percorre o source ate o final e para no final do destino deixando o espaço para o '\0'
    while (src[i] != '\0' && j + 1 < max_len) {

        // Lê o byte atual como unsigned char (0 a 255) pra não virar número negativo nos acentos
        unsigned char c = (unsigned char)src[i];

        // Checa se os 2 bytes formam uma maiúscula acentuada UTF-8:
        // 1º byte == 0xC3 (195) e 2º byte entre 0x80 (128) e 0x9E (158)
        if (c == 0xC3 && (unsigned char)src[i + 1] >= 0x80 && (unsigned char)src[i + 1] <= 0x9E) {
            if (j + 2 >= max_len) break; // garante espaço pros 2 bytes + o '\0' final

            dst[j++] = (char)0xC3;                               // mantém o 1º byte igual
            dst[j++] = (char)((unsigned char)src[i + 1] + 0x20); // soma 32 (0x20) no 2º byte pra virar minúscula
            i += 2; // pula os 2 bytes que já foram lidos
        } else {
            // Letra comum sem acento (1 byte) tolower() normal resolve
            dst[j++] = (char)tolower(c);
            i++;
        }
    }

    dst[j] = '\0'; // fecha a string pra não ler lixo de memória
}

// Compara duas strings inteiras ignorando maiúscula/minúscula e acentos.
// Usada no relatório e no Merge Sort .
int comparar_texto_ci(const char *s1, const char *s2) {
    char b1[256], b2[256]; // cópias temporárias pra não alterar os textos originais

    normalizar_utf8_min(s1, b1, sizeof(b1));*
    normalizar_utf8_min(s2, b2, sizeof(b2));

    // Devolve 0 se forem iguais, ou <= 0 se b1 vier antes na ordem alfabética
    return strcmp(b1, b2);
}

// Verifica se o pedaço digitado na busca aparece dentro do texto do livro 
// - ignorando caixa e acentos
static int contem_texto(const char *texto, const char *busca) {
    char texto_min[256];
    char busca_min[256];

    normalizar_utf8_min(texto, texto_min, sizeof(texto_min));
    normalizar_utf8_min(busca, busca_min, sizeof(busca_min));

    // strstr procura se 'busca_min' aparece em qualquer pedaço de texto_min
    return strstr(texto_min, busca_min) != NULL;
}

// Cria e preenche a struct Livro (usa const char* pra receber strings sem risco de alterá-las)
Livro criar_livros(int id, const char *titulo, const char *autor, int ano, const char *categoria) {
   
    // Cria a struct local na Stack (neste momento os campos ainda têm lixo de memória)
    Livro novo_livro;

    novo_livr// Cria a struct local na Stack (neste momento os campos ainda têm lixo de memória)
    novo_livro.ano = ano;

    // Usa strncpy com (tamanho - 1) e trava o '\0' no final pra evitar invasão de memória (buffer overflow)
    strncpy(novo_livro.titulo, titulo, sizeof(novo_livro.titulo) - 1);
    novo_livro.titulo[sizeof(novo_livro.titulo) - 1] = '\0';

    strncpy(novo_livro.autor, autor, sizeof(novo_livro.autor) - 1);
    novo_livro.autor[sizeof(novo_livro.autor) - 1] = '\0';

    strncpy(novo_livro.categoria, categoria, sizeof(novo_livro.categoria) - 1);
    novo_livro.categoria[sizeof(novo_livro.categoria) - 1] = '\0';

    return novo_livro;
}

// Imprime todos os campos de um único livro formatados
void imprimir_livro(Livro l) {
    printf("\nID: %d\nTÍTULO: %s\nAUTOR: %s\nANO: %d\nCATEGORIA: %s",
           l.id, l.titulo, l.autor, l.ano, l.categoria);
}

// Procura um livro pelo ID e retorna o índice dele no vetor 
int buscar_por_id(const VetorLivros *v, int id) {
    for (int i = 0; i < v->tamanho; i++) {
        if (v->livros[i].id == id) {
            return i; // achou, devolve a posição no vetor
        }
    }
    return -1; // percorreu tudo e não encontrou
}

// Lista todos os livros cadastrados no vetor
void listar_livros(const VetorLivros *v) {
    if (v->tamanho == 0) {
        printf("\nNenhum livro cadastrado ainda.\n");
        return;
    }

    for (int i = 0; i < v->tamanho; i++) {
        imprimir_livro(v->livros[i]);
        printf("\n------------------------\n");
    }
}

// Busca livros por pedaço do título (substring)
void buscar_por_titulo(const VetorLivros *v, const char *titulo) {
    int achou = 0;
    for (int i = 0; i < v->tamanho; i++) {
        if (contem_texto(v->livros[i].titulo, titulo)) {
            imprimir_livro(v->livros[i]);
            printf("\n------------------------\n");
            achou = 1;
        }
    }
    if (achou == 0)
        printf("\nNenhum livro encontrado com o título \"%s\".\n", titulo);
    }
}

// Busca livros pelo nome do autor
void buscar_por_autor(const VetorLivros *v, const char *autor) {
    int achou = 0;
    for (int i = 0; i < v->tamanho; i++) {
        if (contem_texto(v->livros[i].autor, autor)) {
            imprimir_livro(v->livros[i]);
            printf("\n------------------------\n");
            achou = 1;
        }
    }
    if (achou == 0)
        printf("\nNenhum livro encontrado do autor \"%s\".\n", autor);
    }
}

// Busca livros pela categoria
void buscar_por_categoria(const VetorLivros *v, const char *categoria) {
    int achou = 0;
    for (int i = 0; i < v->tamanho; i++) {
        if (contem_texto(v->livros[i].categoria, categoria)) {
            imprimir_livro(v->livros[i]);
            printf("\n------------------------\n");
            achou = 1;
        }
    }
    if (achou == 0 )
        printf("\nNenhum livro encontrado na categoria \"%s\".\n", categoria);
    }
}

// Gera o relatório completo do acervo (total, mais antigo/recente e agrupamento por categoria).
// Usa 'const' porque apenas consulta o vetor sem alterar nenhum dado.
void gerar_relatorios(const VetorLivros *v) {
    printf("\n========== RELATÓRIO DO ACERVO ==========\n");

    // Proteção obrigatória: se não houver livros, encerra antes de acessar o índice [0] abaixo
    if (v->tamanho == 0) {
        printf("Nenhum livro cadastrado para gerar relatório.\n");
        printf("=========================================\n");
        return;
    }

    // 1. Quantidade total de livros 
    printf("Total de livros cadastrados: %d\n", v->tamanho);

    // 2.Relatório do mais antigo e o mais recente
    int idx_antigo = 0;
    int idx_recente = 0;

    for (int i = 1; i < v->tamanho; i++) {
        if (v->livros[i].ano < v->livros[idx_antigo].ano) {
            idx_antigo = i; // encontrou um livro com ano menor
        }
        if (v->livros[i].ano > v->livros[idx_recente].ano) {
            idx_recente = i; // encontrou um livro com ano maior
        }
    }

    printf("Livro mais antigo: \"%s\" (%d)\n", v->livros[idx_antigo].titulo, v->livros[idx_antigo].ano);
    printf("Livro mais recente: \"%s\" (%d)\n", v->livros[idx_recente].titulo, v->livros[idx_recente].ano);

    // 3. Quantidade por categoria com para criar um vetor auxiliar já zerado na Heap
    printf("\nQuantidade por categoria:\n");
    int *contado = (int *)calloc(v->tamanho, sizeof(int));
    if (contado == NULL) {
        perror("Erro de memória no relatório"); // tratamento caso falte memória
        return;
    }

    for (int i = 0; i < v->tamanho; i++) {
        if (contado[i] == 1) continue; // pula se a categoria deste livro já foi somada antes

        int qtd = 1; // começa contando o próprio livro 'i'
        for (int j = i + 1; j < v->tamanho; j++) {
            // Agrupa categorias iguais ignorando maiúsculas/minúsculas e acentos UTF-8
            if (comparar_texto_ci(v->livros[i].categoria, v->livros[j].categoria) == 0) {
                qtd++;
                contado[j] = 1; // marca como contado para não repetir no relatório
            }
        }
        printf("  - %s: %d livro(s)\n", v->livros[i].categoria, qtd);
    }

    // Libera o vetor auxiliar da Heap para evitar vazamento de memória (memory leak)
    free(contado);
    printf("=========================================\n");
}