#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include "arquivo.h"
#include "livro.h"
#include "vetor.h"

// Salvar e carregar de arquivo de texto 

int salvar_texto(const VetorLivros *v){         //usa const pra deixar claro q nao vai alterar o v na função
    if (v == NULL || v->tamanho == 0) {         //se o ponteiro for inválido ou se nao tiver nenhum livro
        printf("Erro! Nenhum livro para salvar.\n");            //avisa que não tem livros pra salvar
        return 0;       //sai da função pra evitar com que o arquivo seja zerado
    }

    FILE *fp = fopen(TXT, "w");     //abre o arquivo de texto usando o alias setado no .h em modo de escrita, se o arquivo nao existir ele cria se existir sobrescreve
    if (fp == NULL) {
        return 0;           //sai da função se não conseguir abrir o arquivo para escrever
    }

    for (int i = 0; i < v->tamanho; i++) {          //percorre todos os livros da biblioteca
        fprintf(fp, "%d;%s;%s;%d;%s\n", v->livros[i].id, v->livros[i].titulo, v->livros[i].autor, v->livros[i].ano, v->livros[i].categoria);    //grava cada lviro na forma ID;Titulo;Autor;Ano;Categoria no arquivo
    }

    fclose(fp);     //fecha o arquivo pra liberar ele da memoria
    return 1;               //retorna 1 se tudo for gravado com sucesso
}


int carregar_texto(VetorLivros *v){         //sem const pq v vai ser alterado na funçãoooo
    if (v == NULL){     //sai da função se o ponteiro for nulo pra evitar travar o programa
        return 0;
    }

    FILE *fp = fopen(TXT, "r");             ////abre o arquivo de texto usando o alias setado no .h em modo de leitura
    if (fp == NULL) {
        return 0;           //retorna 0 se não conseguir abrir o arquivo para ler
    }

    char linha[512];            //vetor temporário pra caber a linha do arquivo q contém todos os dados de um livro
    int carregados = 0;     //conta quantos livros válidos foram realmente carregados

    while (fgets(linha, sizeof(linha), fp) != NULL) {       //lê uma linha inteira do arquivo e guarda em linha até chegar no EOF quando retorna null, enquanto nao chegar:
        linha[strcspn(linha, "\r\n")] = '\0';           //remove o \r se o arquivo tiver sido salvo no windows e o \n e coloca \0

        if (linha[0] == '\0') {
            continue;                                     //ignora linhas vazias voltando pro while e continua lendo o resto
        }            
        
        //usa o strtok pra separar a linha em tokens divididos pelo ; e recebe o endereço de cada um colocando nos ponteiros
        char *token_id        = strtok(linha, ";");     //troca o primeiro ; por \0
        char *token_titulo    = strtok(NULL, ";");     //o null serve pra dizer pro strtok começar de onde ele parou anteriormente
        char *token_autor     = strtok(NULL, ";");
        char *token_ano       = strtok(NULL, ";");          //se algum campo nao existir ele recebe null
        char *token_categoria = strtok(NULL, ";");

        if (token_id != NULL && token_titulo != NULL && token_autor != NULL && token_ano != NULL && token_categoria != NULL) {      //garante q os 5 campos existam
            //limpa espaços ou tabs de todos os campos
            limpar_espacos(token_id);
            limpar_espacos(token_titulo);
            limpar_espacos(token_autor);
            limpar_espacos(token_ano);
            limpar_espacos(token_categoria);

            char *end_id = NULL;        //iniciados com null por questão de boa prática pra evitar q tenha lixo dentro
            char *end_ano = NULL;       // esse parametro serve pro if abaixo checar se a função conseguiu ler a string até chegar no final \0
            long id = strtol(token_id, &end_id, 10);      //strtol anda as letras da string convertendo digitos '0' a '9' em números e quando acha algo que nao seja 
            long ano = strtol(token_ano, &end_ano, 10);     //isso ele para e guarda o endereço desse caracter e bota no end_id ou ano e devolve o numero que deu pra montar até ali pro id

            //se o id e ano nao tiver vazio e os caracteres digitados forem validos
            // impede números negativos ou 0 e garante q os de texto nao ficaram vazios de de limpar os espaços e tabs
            if (*token_id != '\0' && *end_id == '\0' && *token_ano != '\0' && *end_ano == '\0' && id > 0 && ano > 0 && token_titulo[0] != '\0' && token_autor[0] != '\0' && token_categoria[0] != '\0') {

                Livro novo = criar_livros((int)id, token_titulo, token_autor, (int)ano, token_categoria);       //monta o livro com as informações
                if (cadastrar_livro(v, novo) == 1) {        //coloca o livro na biblioteca e só contabiliza se deu certo
                    carregados++;
                }
            }       //se algo do if for invalido o sistema apenas ignora a linha com defeito
        }
    }

    fclose(fp);     //fecha o arquivo

    if (carregados > 0) {
        return 1;      //retorna 1 só se carregou pelo menos um livro válido
    } else {
        return 0;
    }
}




// Salvar e carregar de arquivo binário 

int salvar_binario(const VetorLivros *v){
    if (v == NULL || v->tamanho == 0) {     //checa tbm se o ponteiro for inválido ou se nao tiver nenhum livro
        printf("Erro! Nenhum livro para salvar.\n");
        return 0;
    }

    FILE *fp = fopen(BIN, "wb");            //abre o arquivo em modo de escrita em binário
    if (fp == NULL) {
        return 0;           //retorna 0 se não conseguir abrir o arquivo para escrever
    }

    fwrite(v->livros, sizeof(Livro), v->tamanho, fp);   //salva todos os livros no arquivo de uma vez só copiando todos os bytes igual estão na memoria

    fclose(fp);     //fecha arquivo
    return 1;       //volta 1 se der tudo certo
}


int carregar_binario(VetorLivros *v){
    if (v == NULL) {
        return 0;         //fecha a função se o ponteiro for nulo pra evitar gravar livro em endereço inexistente
    }

    FILE *fp = fopen(BIN, "rb");            //abre o arquivo em modo de leitura em binário
    if (fp == NULL) {
        return 0;           //retorna 0 se não conseguir abrir o arquivo para ler
    }

    Livro livro_temp;           //cria um struct de livro temporário para receber livro a livro
    int carregados = 0;     //contador de quantos livros validos conseguiu ler
                                                                    //
    while(fread(&livro_temp, sizeof(Livro), 1, fp) == 1){        //le os livros do arquivo direto pra livro_temp. le 1 por 1 pra deixar que o vetor va aumentando e q 
                                                                    //nao estoure com mts livros e enquanto consegue ler os livros:
        livro_temp.titulo[sizeof(livro_temp.titulo) - 1] = '\0';
        livro_temp.autor[sizeof(livro_temp.autor) - 1] = '\0';          //garante que vai ter um \0 no final das strings pra caso o arquivo bin esteja corrompido
        livro_temp.categoria[sizeof(livro_temp.categoria) - 1] = '\0';

        //garante q id e ano sao positivos e que as strings não são vazias
        if (livro_temp.id > 0 && livro_temp.ano > 0 && livro_temp.titulo[0] != '\0' && livro_temp.autor[0] != '\0' && livro_temp.categoria[0] != '\0') {
            if (cadastrar_livro(v, livro_temp) == 1) {         //grava na biblioteca o livro do livro_temp e se der certo:
                carregados++;       //aumenta a contagem dos válidos
            }
        }   //se algo tiver errado vai pro próximo livro do arquivo

    }       //isso roda até o final do arquivo lendo todos os livros

    fclose(fp);     //fecha o arquivo
    if (carregados > 0) {
        return 1;      //retorna 1 só se carregou pelo menos um livro válido pra evitar carregar de arquivo vazio
    } else {
        return 0;
    }
}





// relatório em CSV

int relatorio_csv(const VetorLivros *v){        //usa const pq nao vai alterar o vetor dinamico na função
    if (v == NULL || v->tamanho == 0) {     //se o ponteiro for invalido ou nao existir nenhum livro na biblioteca:
        return 0; // encerra a função para não gerar relatório vazio
    }

    FILE *fp = fopen(CSV, "w");     //abre o arquivo csv no modo de escrita
    if (fp == NULL) {
        return 0;       //se não conseguir abrir o arquivo encerra a função
    }

    fprintf(fp, "\xEF\xBB\xBF");    // faz o excel reconhecer o resto do arquivo em utf-8 pra caso o csv seja aberto nele

    // mais antigo e mais recente usando a lógica do vetor.c
    int idx_antigo = 0, idx_recente = 0;        //seta o mais recente e mais antigo como o primeiro livro
    for (int i = 1; i < v->tamanho; i++) {      //já começa no segundo livro pra comparar com o primeiro setado antes e percorre todos os livros
        if (v->livros[i].ano < v->livros[idx_antigo].ano){  //se o ano do livro checado for menor que o do mais antigo até agora
            idx_antigo = i;     // o mais antigo recebe o checado
        }
        if (v->livros[i].ano > v->livros[idx_recente].ano){     //se for maior que o mais recente
            idx_recente = i;        //mais recente recebe ele
        }
    }

    //escrita do resumo no modo csv usando ; pra separar colunas ao inves de , pra preservar as dos títulos
    fprintf(fp, "RELATÓRIO DO ACERVO DA BIBLIOTECA\n");
    fprintf(fp, "MÉTRICA;VALOR\n");
    fprintf(fp, "Total de livros;%d\n", v->tamanho);
    fprintf(fp, "Livro mais antigo;%s (%d)\n", v->livros[idx_antigo].titulo, v->livros[idx_antigo].ano);
    fprintf(fp, "Livro mais recente;%s (%d)\n\n", v->livros[idx_recente].titulo, v->livros[idx_recente].ano);

    fprintf(fp, "DISTRIBUIÇÃO POR CATEGORIA\n");
    fprintf(fp, "CATEGORIA;QUANTIDADE\n");

    int *contado = (int *)calloc(v->tamanho, sizeof(int));  //aloca na heap um vetor de inteiros de tamanho igual ao tamanho da biblioteca e zera tudo

    if (contado != NULL) {      //checa se conseguiu alocar o vetor, se não ele pula a contagem de categorias, se conseguiu:
        for (int i = 0; i < v->tamanho; i++) {      //percorre todos os livros
            if (contado[i] == 1){   //checa se o livro ja foi contado
                continue;          // se já entao volta pro loop e passa pro próximo livro 
            }
            int qtd = 1;        //se não entao inicia a contagem com ele
            for (int j = i + 1; j < v->tamanho; j++) {      //varre os livros da frente do atal
                if (comparar_texto_ci(v->livros[i].categoria, v->livros[j].categoria) == 0) {   //compara a string do atual com os seguintes se voltar 0 é a mesma categoria
                    qtd++;      //aumenta a contagem
                    contado[j] = 1;     //marca o livro checado como lido
                }
            }
            fprintf(fp, "%s;%d\n", v->livros[i].categoria, qtd);    // escreve o nome da categoria e a quantidade quanto termina de contar todos dela
        }
        free(contado);      //libera o vetor de contados
    }

    fprintf(fp, "\nACERVO COMPLETO\n");
    fprintf(fp, "ID;TÍTULO;AUTOR;ANO;CATEGORIA\n");
    for (int i = 0; i < v->tamanho; i++) {      //percorre todos os livros
        fprintf(fp, "%d;%s;%s;%d;%s\n",v->livros[i].id, v->livros[i].titulo, v->livros[i].autor, v->livros[i].ano, v->livros[i].categoria); 
    }       //grava no csv os livros e suas infos em linhas na forma ID;Título;Autor;Ano;Categoria

    fclose(fp);     //fecha o arquivo pra evitar vazamento
    return 1;       //retorna 1 quando for um sucesso
}




//autenticação de usuarios 

int autenticar_usuario(void) {
    FILE *fp = fopen(USERS, "rb");      //abre o arquivo de usuários no modo leitura binário
    if (fp == NULL) {                  
        fp = fopen(USERS, "wb");        ////se nao conseguir abrir o arquivo tenta criar um novo
        if (fp == NULL) {               //se nao conseguir criar printa a mensagem de erro e encerra
            printf("Erro: não foi possível criar %s.\n", USERS);
            return 0;
        }

        Usuario padrao = {0};           //declara uma struct de usuário e zera todos os bytes do struct pra evitar gravar lixo de memoria
        strcpy(padrao.login, "admin");                  //copia admin e 1234 pro login e pra senha do usuario padrao zerado
        strcpy(padrao.senha, "1234");

        fwrite(&padrao, sizeof(Usuario), 1, fp);        //grava o bloco do usuario padrao no arquivo
        fclose(fp);             
    } else {                //fecha o arquivo em ambos os casos
        fclose(fp);
    }

    //vetores pro login digitado
    char login_digitado[50];
    char senha_digitada[50];

    for (int tentativa = 1; tentativa <= 3; tentativa++) {  //loop que roda enquanto não tiver extrapolado as tentativas

        limpar_tela();  //limpa o terminal a cada tentativa
        printf("  ╭────────────────────────────────────────────╮\n");
        printf("  │        PORTAL DE ACESSO • LMS              │▒▒\n");
        printf("  │        Tentativa %d de 3                    │▒▒\n", tentativa);
        printf("  ╰────────────────────────────────────────────╯▒▒\n");
        printf("    ▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒\n\n");

        printf(" ▸ Usuário : ");
        ler_string(login_digitado, sizeof(login_digitado));
                                                                //le os 2 campos usando ler_string pra já tirar espaço extra e limpar o buffer
        printf(" ▸ Senha   : ");
        ler_string(senha_digitada, sizeof(senha_digitada));         


        fp = fopen(USERS, "rb");        //abre o arquivo de usuarios no modo de leitura
        if (fp == NULL) {
            printf("Erro ao abrir arquivo de usuários.\n");     //se não conseguir sai da função mas antes avisa o motivo
            return 0;
        }

        Usuario user_file;      //struct pra receber o usuario lido do arquivo
        int autenticado = 0;        //variavel pra checar se autenticou

        while (fread(&user_file, sizeof(Usuario), 1, fp) == 1) {            //grava os usuarios do arquivo pra struct 1 a 1 enquanto ainda tiver usuários
            user_file.login[sizeof(user_file.login) - 1] = '\0';
            user_file.senha[sizeof(user_file.senha) - 1] = '\0';    //garante a finalização das strings pra caso de arquivo corrompido igual no carregar_texto

            if (strcmp(login_digitado, user_file.login) == 0 && strcmp(senha_digitada, user_file.senha) == 0){  //compara letra a letra o login digitado e o do arquivo e tem q ser exatamente igual
                autenticado = 1;                        //se forem marca como autenticado
                break;      //sai do while
            }
        }
        fclose(fp);     //fecha o arquivo dps q sai do while

        if (autenticado == 1){      //se o login bateu antes
            printf("\nAcesso liberado! Bem-vindo, %s.\n", login_digitado);  //cita o login e avisa que liberou
            pausar_tela();                                                      //só pra esperar um enter e pausar a tela como sempre
            return 1;                                                     //retorna 1 e sai da função com sucesso
        }

        //se chega aq é pq nao entrou no if de autenticado então ta incorreto
        printf("\nUsuário ou senha incorretos!\n");
        if (tentativa < 3){                            //se tiver errado e ainda houver chances só pausa a tela e espera o enter pra tentar dnv
            pausar_tela();  
        }   //na 3 tentativa passa direto desse if e mostra o encerramento de baixo
    }

    printf("\nLimite de tentativas excedido. Encerrando o sistema.\n");
    return 0;       //avisa q acabou as tentativas e sai da função retornando 0
}