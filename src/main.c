// includes de sistema
#include <stdio.h>
#include <string.h>
#include <errno.h>      //sendo usado para especificação de erro na abertura do arquivo de título
#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN // evita headers pesados e conflitos de macros
    #include <windows.h>        //sendo usado para setar utf8 no terminal windows
#endif
#include <locale.h>             //sendo usado para setar utf8

//includes locais
#include "utils.h"
#include "vetor.h"
#include "livro.h"
#include "arquivo.h"

int main(){
    #ifdef _WIN32
        SetConsoleCP(CP_UTF8);
        SetConsoleOutputCP(CP_UTF8);
        if (setlocale(LC_ALL, ".UTF-8") == NULL) {
            printf("Erro ao configurar UTF-8.\n");
        }
    #else
        if (setlocale(LC_ALL, "") == NULL) {
            printf("Erro ao configurar UTF-8.\n");
        }
    #endif      //tentativa de aplicação de UTF-8 para windows e linux

    //autenticação. se voltar 0 é porque não autenticou aí fecha o programa, caso contrário só continua
    if (autenticar_usuario() == 0) {
        return 0;
    }

    VetorLivros biblioteca;             //reservando a biblioteca na memória
    inicializar(&biblioteca, 10);       //aloca o espaço inicial da biblioteca para 10 livros
    int origem_dados = 0, escolha, ch, executando = 1;      // origem dados: 0 = vazio, 1 = .dat, 2 = .txt

    if (carregar_binario(&biblioteca) == 1) {
        origem_dados = 1;       //1 é .dat
    } else if (carregar_texto(&biblioteca) == 1) {          //feito assim para que o aviso apareça uma vez apenas e dentro do loop para não ser limpo antes
        origem_dados = 2;       //2 é txt
    } else{
        origem_dados = 3;       //não carregou nenhum
    }

    do {
        limpar_tela();          // limpa as info anteriores no terminal pro novo menu aparecer

        if (origem_dados == 1) {
            printf("[Info] ▸ Dados carregados automaticamente de livros.dat\n");
            origem_dados = 0;       //zera pra não aparecer toda hora junto do menu
        } else if (origem_dados == 2) {
            printf("[Info] ▸ Dados carregados automaticamente de livros.txt\n");
            origem_dados = 0;
        } else if (origem_dados == 3) {
            printf("[Info] ▸ Os dados não foram carregados dos arquivos\n");
            origem_dados = 0;
        }

        FILE *title = fopen("data/title.txt", "r");             //tenta abrir o arquivo de título no modo leitura
        if (title == NULL){ 
            printf("\nAviso: Não foi possível carregar title.txt (%s)\n", strerror(errno));           //se não conseguir abrir avisa e detalha o erro com strerror
        } else{
            while ((ch = fgetc(title)) != EOF ){            //printa o título do programa presente no title.txt um caractere por vez até chegar no EOF
                    printf("%c", ch);
                }
            fclose(title);
        }

        printf("\n╭────────────────────────────────────────────╮\n");
        printf("│           SISTEMA DE BIBLIOTECA • LMS      │▒▒\n");
        printf("├────────────────────────────────────────────┤▒▒\n");
        printf("│ [1] Cadastrar        [6] Salvar binário    │▒▒\n");
        printf("│ [2] Listar           [7] Carregar texto    │▒▒\n");
        printf("│ [3] Buscar           [8] Carregar binário  │▒▒\n");       //menu de opções
        printf("│ [4] Remover por ID   [9] Relatórios        │▒▒\n");
        printf("│ [5] Salvar texto                           │▒▒\n");
        printf("╰───────────────╡ [0] Sair ╞─────────────────╯▒▒\n");
        printf("  ▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒\n");
        printf("\n ▸ Escolha uma opção: ");
        escolha = ler_inteiro();            //le o número usando ler_inteiro pra já limpar o buffer e checar se de fato é um inteiro

        switch (escolha){
            case 1:
                // Cadastrar livro
                limpar_tela();          //todo case usa um no início pra que todos as telas aparecem 'acima' da outra e não abaixo
                
                int id_cadastro = 0, ano = 0;
                char titulo[100], autor[100], categoria[50];    //informações necessárias do struct dos livros

                printf("\n--- Cadastrar Livro ---\n");
                printf(" ▸ ID: ");
                id_cadastro = ler_inteiro();
                while (id_cadastro <= 0) {              //se o primeiro numero digitado nao for maior que zero ele entra nesse loop que cessa quando é > 0
                    printf("ID inválido! Digite um número maior que zero: ");
                    id_cadastro = ler_inteiro();
                }

                printf(" ▸ Título: ");
                ler_string(titulo, 100);            //le a string usando essa função que limpa espaços, tira \n e limpa buffer

                printf(" ▸ Autor: ");
                ler_string(autor, 100);

                printf(" ▸ Ano: ");
                ano = ler_inteiro();
                while (ano <= 0 || ano > 2026) {
                    printf("Ano inválido! Digite um ano entre 1 e 2026: ");
                    ano = ler_inteiro();
                }           //mesma lógica da leitura do id

                printf(" ▸ Categoria: ");
                ler_string(categoria, 50);

                livro novo = criar_livros(id_cadastro, titulo, autor, ano, categoria);       //montagem do struct do livro com as info adquiridas

                if (cadastrar_livro(&biblioteca, novo) == 1){           //criação do livro usando o livro 'novo' criado com as info adquiridas
                    printf("\nLivro cadastrado com sucesso!\n");
                }
                
                pausar_tela();          // pausa esperando um enter pra que não saia imediatamente dessa tela
                break;

            case 2:
                // Listar livros
                limpar_tela();

                printf("1) Ordenar por título\n2) Ordenar por ano\n");
                int escolha_ordenar = ler_inteiro();        //variável de escolha específica para essa case para clareza no código

                if (escolha_ordenar != 1 && escolha_ordenar != 2) {     //checa se a opção digita é válida
                    printf("Opção inválida! Retornando ao menu.\n");
                    pausar_tela();          
                    break;
                }

                if (biblioteca.tamanho > 0){        //se a biblioteca não estiver vazia
                    ordenar_livros(&biblioteca, escolha_ordenar);       //ordena os livros na memória da forma escolhida
                }
                listar_livros(&biblioteca);     //printa os livros organizadamente

                pausar_tela();
                break;

            case 3:
                // Buscar livros
                limpar_tela();

                int escolha_buscar = 0;
                char termo[100];    //string que vai conter o titulo autor ou categoria
                printf("1) Buscar por título (substring)\n2) Buscar por autor\n3) Buscar por categoria\n");
                escolha_buscar = ler_inteiro();

                if(escolha_buscar == 1){        //busca pelo livro usando a função pro tipo de busca
                    printf(" ▸ Digite o título da obra: ");
                    ler_string(termo, 100);
                    buscar_por_titulo(&biblioteca, termo);

                } else if(escolha_buscar == 2){
                    printf(" ▸ Digite o autor da obra: ");
                    ler_string(termo, 100);
                    buscar_por_autor(&biblioteca, termo);

                } else if(escolha_buscar == 3){
                    printf(" ▸ Digite a categoria da obra: ");
                    ler_string(termo, 50);
                    buscar_por_categoria(&biblioteca, termo);
                    
                } else{     // se a opção for inválida
                    printf("Opção inválida! Retornando ao menu.\n");
                }

                pausar_tela();
                break;

            case 4:
                // Remover livro
                limpar_tela();

                int id_remover = 0;
                printf("Digite o ID do livro que será removido: ");
                id_remover = ler_inteiro();

                if(remover_livro(&biblioteca, id_remover) == 1){        //faz a remoção e já checa se foi feita corretamente
                    printf("\nLivro removido com sucesso!\n");
                } else{ 
                    printf("\nLivro com ID %d não encontrado.\n", id_remover); 
                }

                pausar_tela();
                break;

            case 5:
                // Salvar em texto
                limpar_tela();

                if(salvar_texto(&biblioteca) == 1){     //já chama a função e já checa se deu certo
                    printf("Arquivo de texto salvo com sucesso!\n");
                } else{
                    printf("Não foi possível salvar no arquivo.\n");
                };

                pausar_tela();
                break;

            case 6:
                // Salvar em binario
                limpar_tela();

                if(salvar_binario(&biblioteca) == 1){       // chama a função e já checa se deu certo
                    printf("Arquivo binário salvo com sucesso!\n");
                } else{
                    printf("Não foi possível salvar no arquivo.\n");
                };

                pausar_tela();
                break;

            case 7: {
                // Carregar de texto
                limpar_tela();

                if (biblioteca.tamanho > 0) {       //se a biblioteca não estiver vazia
                    printf("Aviso: Os %d livros atuais em memória serão substituídos.\n", biblioteca.tamanho);  //aviso de sobrescrever
                    
                    printf("Deseja continuar?\n1 - Sim\n2 - Não\n");
                    int escolha_carregartxt = ler_inteiro();        // já cria a variável e já le o valor

                    //se digitar 1 passa direto pelos dois blocos
                    // se for 2 para no primeiro if e cancela
                    //se não for nenhum dos dois vai pro else if e volta pro menu tbm
                    if (escolha_carregartxt == 2) {
                        printf("Operação cancelada.\n");
                        pausar_tela();
                        break;
                    } else if (escolha_carregartxt != 1) {
                        printf("Opção inválida! Retornando ao menu.\n");
                        pausar_tela();
                        break;
                    } 
                }

                VetorLivros temp;       //cria uma struct temporária de biblioteca chamada temp
                inicializar(&temp, 10);     //inicializa ela com 10 espaços pra livros

                if (carregar_texto(&temp) == 1) {       //execução de função e checagem no if na mesma linha. se conseguir carregar:
                    liberar(&biblioteca);       //limpa a biblioteca real do programa
                    biblioteca = temp;          // passa a temp pra biblioteca do programa
                    printf("Dados carregados com sucesso! (total: %d livros)\n", biblioteca.tamanho);
                } else {
                    liberar(&temp);         // se não conseguir carregar limpa a temp pra evitar vazamento de mem
                    printf("Falha ao abrir o arquivo de texto. Os dados atuais foram mantidos.\n");
                }

                pausar_tela();
                break;
            }

            case 8: {
                // carregar de binário
                limpar_tela();

                if (biblioteca.tamanho > 0) {
                    printf("Aviso: Os %d livros atuais em memória serão substituídos.\n", biblioteca.tamanho);   //aviso de sobrescrever
                    printf("Deseja continuar?\n1 - Sim\n2 - Não\n");
                    int escolha_carregarbin = ler_inteiro();

                    //mesma lógica da escolha do case anterior
                    if (escolha_carregarbin == 2) {
                        printf("Operação cancelada.\n");
                        pausar_tela();
                        break;
                    } else if (escolha_carregarbin != 1) {
                        printf("Opção inválida! Retornando ao menu.\n");
                        pausar_tela();
                        break;
                    } 
                }

                VetorLivros temp;       //cria uma biblioteca temporaria na memória
                inicializar(&temp, 10);

                if (carregar_binario(&temp) == 1) {
                    liberar(&biblioteca);
                    biblioteca = temp;
                    printf("Dados carregados com sucesso! (total: %d livros)\n", biblioteca.tamanho);
                } else {
                    liberar(&temp);
                    printf("Falha ao abrir o arquivo binário. Os dados atuais foram mantidos.\n");
                }

                pausar_tela();
                break;
            }
            
            case 9:
                // Relatorios
                limpar_tela();

                gerar_relatorios(&biblioteca);

                printf("\nDeseja exportar esse relatório para CSV?\n1 - Sim\n2 - Não\n");
                escolha = ler_inteiro();

                if (escolha == 1) {
                        if (relatorio_csv(&biblioteca) == 1) {
                            printf("\nRelatório exportado com sucesso para data/relatorio.csv!\n");
                        } else {
                            printf("\nNão foi possível exportar o relatório (acervo vazio ou erro no arquivo).\n");
                        }
                    } else if (escolha == 2) {
                        break;
                    } else {
                        printf("Opção inválida! Retornando ao menu.\n");
                    }

                pausar_tela();
                break;

            case 0:
                limpar_tela();  
                printf("\nDeseja salvar antes de encerrar?\n1 - Sim\n2 - Não\n");
                escolha = ler_inteiro();

                if (escolha == 1){
                    printf("\n1 - Salvar dados em arquivo de texto\n2 - Salvar dados em arquivo binário\n");
                    escolha = ler_inteiro();

                    if (escolha == 1) {
                        if(salvar_texto(&biblioteca) == 1){
                            printf("Arquivo de texto salvo com sucesso!\n");
                            executando = 0;
                        } else{
                            printf("Não foi possível salvar no arquivo. Retornando ao menu.\n");
                            pausar_tela();
                        }
                        
                    } else if (escolha == 2) {
                        
                        if(salvar_binario(&biblioteca) == 1){
                            printf("Arquivo binário salvo com sucesso!\n");
                            executando = 0;
                        } else{
                            printf("Não foi possível salvar no arquivo. Retornando ao menu.\n");
                            pausar_tela();
                        }

                    } else {
                        printf("Opção inválida! Retornando ao menu.\n");
                        pausar_tela();
                    }

                } else if(escolha == 2){
                    executando = 0;
                } else {
                    printf("Opção inválida! Retornando ao menu.\n");
                    pausar_tela();
                }
                break;

            default:
                printf("Opção inválida! Tente novamente.\n");
                pausar_tela();
                break;
        }
    } while (executando != 0);

    liberar(&biblioteca);
    printf("\nSistema encerrado.\n");
    
    return 0;
}