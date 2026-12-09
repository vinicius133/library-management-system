// includes de sistema
#include <stdio.h>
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
    #ifdef _WIN32       //checa se tá no windows
        if (setlocale(LC_ALL, ".UTF-8") == NULL) {      //usa locale.h pra configurar as letras do programa pra utf-8 pra assim aceitar acentos
            printf("UTF-8 não configurado.\n");      //se nao for possível retorna null e avisa
        }
        SetConsoleCP(CP_UTF8);      //usa windows.h e coloca utf-8 na página de entrada de código pra poder receber acentos
        SetConsoleOutputCP(CP_UTF8);        //coloca utf-8 na de saída pra poder mostrar os acentos ou ascii derivados
    #else       //em caso de não ser windows
        if (setlocale(LC_ALL, "") == NULL && setlocale(LC_ALL, "C.UTF-8") == NULL){     //tenta configurar utf-8 de 2 formas, "" checa a configuração padrao que nos linux atuais é utf8
            printf("UTF-8 não configurado.\n");                                      //"c.utf-8" se a primeira falhar tenta essa que é o utf-8 presente na maioria dos linux
        }
    #endif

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

        FILE *title = fopen("data/title.txt", "r");             //abre o arquivo de título no modo leitura
        if (title != NULL){
            while ((ch = fgetc(title)) != EOF ){            //printa o título do programa presente no title.txt um caractere por vez até chegar no EOF
                    printf("%c", ch);
                }
            fclose(title);      //fecha o arquivo pra evitar vazamento de memória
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

                if (buscar_por_id(&biblioteca, id_cadastro) != -1) {        //usa o buscar_por_id pra ver se o id já existe antes de cadastrar de fato tudo e ver o erro lá na frente
                    printf("Já existe um livro cadastrado com o ID %d.\n", id_cadastro);
                    pausar_tela();
                    break;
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

                Livro novo = criar_livros(id_cadastro, titulo, autor, ano, categoria);       //montagem do struct do livro com as info adquiridas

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
                printf("1) Buscar por título\n2) Buscar por autor\n3) Buscar por categoria\n");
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

                if (carregar_texto(&temp) == 1) {       //execução de função e checagem no if na mesma linha. carrega no temp pra checar se carregar deu certo e SÓ dps joga pra biblioteca. se conseguir carregar:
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
                inicializar(&temp, 10);     //inicializa ela com 10 espaços pra livro

                if (carregar_binario(&temp) == 1) {     //carrega e checa na mesma linha, se der certo:
                    liberar(&biblioteca);       //limpa a biblioteca da memória
                    biblioteca = temp;          //a biblioteca de memória agora recebe a temporaria que recebeu do arquivo
                    printf("Dados carregados com sucesso! (total: %d livros)\n", biblioteca.tamanho);
                } else {        //se nao conseguir carregar
                    liberar(&temp);     //limpa a temporária
                    printf("Falha ao abrir o arquivo binário. Os dados atuais foram mantidos.\n");
                }

                pausar_tela();
                break;
            }
            
            case 9:
                // Relatorios
                limpar_tela();

                gerar_relatorios(&biblioteca);      //chama a função de relatórios

                printf("\nDeseja exportar esse relatório para CSV?\n1 - Sim\n2 - Não\n");
                int escolha_relatorio = ler_inteiro();      //recebe a opção escolhida com a função segura de ler

                if (escolha_relatorio == 1) {
                        if (relatorio_csv(&biblioteca) == 1) {      //cria o relatório no arquivo csv e checa se deu tudo certo
                            printf("\nRelatório exportado com sucesso para data/relatorio.csv!\n");
                        } else {        // se tiver dado errado
                            printf("\nNão foi possível exportar o relatório (acervo vazio ou erro no arquivo).\n");
                        }
                    } else if (escolha_relatorio == 2) {
                        break;      //se escolher não ele sai do case
                    } else {        //se digitar algo além de 1 e 2
                        printf("Opção inválida! Retornando ao menu.\n");
                    }

                pausar_tela();
                break;

            case 0:
                //Sair
                limpar_tela();

                printf("\nDeseja salvar antes de encerrar?\n1 - Sim\n2 - Não\n");
                int escolha_sairsalvar = ler_inteiro();     //le a escolha usando a função segura pros inteiros e nomes claros das variáveis

                if (escolha_sairsalvar == 1){       //se quiser salvar antes de sair
                    printf("\n1 - Salvar dados em arquivo de texto\n2 - Salvar dados em arquivo binário\n");
                    int escolha_tiposalvar = ler_inteiro();     //le a escolha igual fiz com a anterior

                    if (escolha_tiposalvar == 1) {      //se escolher em texto
                        if(salvar_texto(&biblioteca) == 1){     //chama a função pra isso e testa se retornou 1 ou seja se foi sucesso
                            printf("Arquivo de texto salvo com sucesso!\n");
                            //usado para evitar uso de return 0 dentro do case já q isso faria a função encerrar direto e não passaria pelo liberar(&biblioteca) causando um vazamento
                            //com o executando ele só sinaliza que tem q parar e faz todo o processo saindo pelo break e passando pelo liberar
                            //tbm só sai quando os salvamentos são um sucesso, evitando que saisse com erro na hora de salvar
                            executando = 0;
                        } else{
                            printf("Não foi possível salvar no arquivo. Retornando ao menu.\n");        //como nao conseguir salvar ele nao roda executando = 0 aqui
                            pausar_tela();
                        }
                        
                    } else if (escolha_tiposalvar == 2) {       //se escolher em bin
                        
                        if(salvar_binario(&biblioteca) == 1){       //chama a função pra isso e testa se foi sucesso
                            printf("Arquivo binário salvo com sucesso!\n");
                            executando = 0;     //marca pra sair de forma segura igual foi feito encima
                        } else{
                            printf("Não foi possível salvar no arquivo. Retornando ao menu.\n");
                            pausar_tela();
                        }

                    } else {
                        printf("Opção inválida! Retornando ao menu.\n");
                        pausar_tela();
                    }

                } else if(escolha_sairsalvar == 2){     //se quiser sair sem salvar
                    executando = 0;     //marca pra sair
                } else {
                    printf("Opção inválida! Retornando ao menu.\n");
                    pausar_tela();
                }
                break;

            default:        //checagem do escolha do menu principal
                printf("Opção inválida! Tente novamente.\n");
                pausar_tela();
                break;
        }
    } while (executando != 0);      //esquanto executando continuar 1 ainda continua no do while, quando vira 0 sai e passa pras linhas debaixo

    liberar(&biblioteca);       //free na biblioteca, limpa o endereço dela, zera o tamanho e o limite
    printf("\nSistema encerrado.\n");
    
    return 0;       //encerra o programa
}