#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"
#include "arquivo.h"
#include "livro.h"
#include "vetor.h"

// Salvar e carregar de arquivo de texto /////////////////////////////////////////////////////
int salvar_texto(const VetorLivros *v){         //usa const 
    if (v == NULL || v->tamanho == 0) {
        printf("Erro! Nenhum livro para salvar.\n");            //para evitar com que o arquivo seja zerado
        return 0;
    }

    FILE *fp = fopen(TXT, "w");     //abre o arquivo de texto usando o alias setado no .h em modo de escrita
    if (fp == NULL) {
        return 0;           //retorna 0 se não conseguir abrir o arquivo para escrever
    }

    for (int i = 0; i < v->tamanho; i++) {          //percorre todos os livros da biblioteca
        fprintf(fp, "%d;%s;%s;%d;%s\n", v->livros[i].id, v->livros[i].titulo, v->livros[i].autor, v->livros[i].ano, v->livros[i].categoria);        //grava na forma ID;Titulo;Autor;Ano;Categoria no arquivo
    }

    fclose(fp);
    return 1;               //retorna 1 se a função for executada com êxito
}


int carregar_texto(VetorLivros *v){ 
    if (v == NULL) return 0;

    FILE *fp = fopen(TXT, "r");             ////abre o arquivo de texto usando o alias setado no .h em modo de leitura
    if (fp == NULL) {
        return 0;           //retorna 0 se não conseguir abrir o arquivo para ler
    }
    char linha[512];            //buffer temporário pra cabera linha do arquivo q contém todos os dados de um livro

    while (fgets(linha, sizeof(linha), fp) != NULL) {       //lê uma linha inteira do arquivo até chegar no EOF
        linha[strcspn(linha, "\r\n")] = '\0';           //remove o \n e o \r se o arquivo tiver sido salvo no windows

        if (linha[0] == '\0') {
            continue;                                     //ignora linhas vazias e continua lendo o resto
        }            
        
        char *token_id        = strtok(linha, ";");
        char *token_titulo    = strtok(NULL, ";");
        char *token_autor     = strtok(NULL, ";");          //usa o strtok pra separar a linha em tokens divididos pelo ; e recebe o enderço de cada um colocando nos ponteiros
        char *token_ano       = strtok(NULL, ";");          //o null sere pra dizer ao strtok começar de onde ele parou anteriormente
        char *token_categoria = strtok(NULL, ";");

        if (token_id != NULL && token_titulo != NULL && token_autor != NULL && token_ano != NULL && token_categoria != NULL) {      //garante q os 5 campos existam

            limpar_espacos(token_id);
            limpar_espacos(token_titulo);
            limpar_espacos(token_autor);
            limpar_espacos(token_ano);
            limpar_espacos(token_categoria);

            char *end_id = NULL;
            char *end_ano = NULL;
            long id = strtol(token_id, &end_id, 10);
            long ano = strtol(token_ano, &end_ano, 10);

            if (*token_id != '\0' && *end_id == '\0' &&
                *token_ano != '\0' && *end_ano == '\0' &&
                id > 0 && ano > 0 &&
                token_titulo[0] != '\0' && token_autor[0] != '\0' && token_categoria[0] != '\0') {

                livro novo = criar_livros((int)id, token_titulo, token_autor, (int)ano, token_categoria);
                cadastrar_livro(v, novo);
            }
        }
    }

    fclose(fp);
    return 1;           //retorna 1 se a função for executada com êxito
}


// Salvar e carregar de arquivo binário //////////////////////////////////////////////////////
int salvar_binario(const VetorLivros *v){
    if (v == NULL || v->tamanho == 0) {
        printf("Erro! Nenhum livro para salvar.\n");
        return 0;
    }

    FILE *fp = fopen(BIN, "wb");            //abre o arquivo em modo de escrita em binário
    if (fp == NULL) {
        return 0;           //retorna 0 se não conseguir abrir o arquivo para escrever
    }

    fwrite(v->livros, sizeof(livro), v->tamanho, fp);

    fclose(fp);
    return 1;
}


int carregar_binario(VetorLivros *v){
    FILE *fp = fopen(BIN, "rb");            //abre o arquivo em modo de leitura em binário
    if (fp == NULL) {
        return 0;           //retorna 0 se não conseguir abrir o arquivo para ler
    }

    livro livro_temp;           //cria um struct de livro temporário
    while(fread(&livro_temp, sizeof(livro), 1, fp) == 1){        //enquanto consegue ler 1 livro do arquivo e salvar no livro_temp
        cadastrar_livro(v, livro_temp);         //grava na biblioteca o livro
    }       //isso roda até o final do arquivo lendo todos os livros

    fclose(fp);     //fecha o arquivo
    return 1;       //retorna 1 se rodar com sucesso
}



// relatório em CSV /////////////////////////////////////////////////
int relatorio_csv(const VetorLivros *v){
    if (v == NULL || v->tamanho == 0) {
        return 0; // para não gerar relatório vazio
    }

    FILE *fp = fopen(CSV, "w");
    if (fp == NULL) {
        return 0;
    }

    // faz o excel reconhecer UTF-8 automaticamente
    fprintf(fp, "\xEF\xBB\xBF");

    // mais antigo e mais recente usando a lógica do vetor.c
    int idx_antigo = 0, idx_recente = 0;
    for (int i = 1; i < v->tamanho; i++) {
        if (v->livros[i].ano < v->livros[idx_antigo].ano) idx_antigo = i;
        if (v->livros[i].ano > v->livros[idx_recente].ano) idx_recente = i;
    }

    fprintf(fp, "RELATÓRIO DO ACERVO DA BIBLIOTECA\n");
    fprintf(fp, "MÉTRICA;VALOR\n");
    fprintf(fp, "Total de livros;%d\n", v->tamanho);
    fprintf(fp, "Livro mais antigo;%s (%d)\n", v->livros[idx_antigo].titulo, v->livros[idx_antigo].ano);
    fprintf(fp, "Livro mais recente;%s (%d)\n\n", v->livros[idx_recente].titulo, v->livros[idx_recente].ano);

    fprintf(fp, "DISTRIBUIÇÃO POR CATEGORIA\n");
    fprintf(fp, "CATEGORIA;QUANTIDADE\n");

    int *contado = (int *)calloc(v->tamanho, sizeof(int));
    if (contado != NULL) {
        for (int i = 0; i < v->tamanho; i++) {
            if (contado[i] == 1) continue;
            int qtd = 1;
            for (int j = i + 1; j < v->tamanho; j++) {
                if (strcmp(v->livros[i].categoria, v->livros[j].categoria) == 0) {           //(comparar_texto_ci(v->livros[i].categoria, v->livros[j].categoria) == 0)
                    qtd++;
                    contado[j] = 1;
                }
            }
            fprintf(fp, "%s;%d\n", v->livros[i].categoria, qtd);
        }
        free(contado);
    }

    fprintf(fp, "\nACERVO COMPLETO\n");
    fprintf(fp, "ID;TÍTULO;AUTOR;ANO;CATEGORIA\n");
    for (int i = 0; i < v->tamanho; i++) {
        fprintf(fp, "%d;%s;%s;%d;%s\n",
                v->livros[i].id,
                v->livros[i].titulo,
                v->livros[i].autor,
                v->livros[i].ano,
                v->livros[i].categoria);
    }

    fclose(fp);
    return 1;
}

