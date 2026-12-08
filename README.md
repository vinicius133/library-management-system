# 📚 Sistema de Gerenciamento de Biblioteca (LMS)


<p align="left">
  <img src="https://img.shields.io/badge/Linguagem-C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C Badge">
  <img src="https://img.shields.io/badge/Build-Makefile-427819?style=for-the-badge&logo=gnu-make&logoColor=white" alt="Makefile Badge">
  <img src="https://img.shields.io/badge/Status-Em%20Desenvolvimento-yellow?style=for-the-badge" alt="Status Badge">
</p>

> [!NOTE]
> **Repositório:** https://github.com/vinicius133/library-management-system
---

> **Projeto Final de Programação de Computadores I**  
> **Sistema de Gerenciamento de Biblioteca** modular escrito em C, com alocação dinâmica na heap, merge sort recursivo, limpeza de entradas e persistência em arquivos em texto e em binário em uma interface de linha de comando com suporte a UTF-8.
---


## Compilação e Execução

```bash
#tenha o make e o gcc instalados

#windows
winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT
#reiniciar o terminal depois da instalação

#linux
sudo apt update && sudo apt install -y build-essential

#compilação e execução (tem que estar na pasta raiz do projeto)
cd <caminho para>/library-management-system/
make                   #compila todo o projeto em um executável
./bibliotecalms        #ou bibliotecalms.exe no windows
make clean             #remove os arquivos objeto e o executável
```
> **Credenciais de acesso**  
> Na primeira execução o sistema inicializa automaticamente o arquivo binário de autenticação `data/usuarios.dat` com o administrador padrão:
> 
> | Usuário | Senha |
> | :--- | :--- |
> | `admin` | `1234` |
---

## Funcionalidades

- [x] **Arquitetura modular**: Separação em `main`, `livro`, `vetor`, `arquivo` e `utils`, junto do `Makefile` multiplataforma e instruções de compilação e execução.
- [x] **Vetor dinâmico**: Capacidade inicial de 10 elementos, crescimento automático com `realloc`, verificação de ponteiros `NULL` e liberação segura (`free`).
- [x] **Cadastro e sanitização de entrada**: Leitura de strings com espaços (`ler_string`), limpeza de buffer e espaços extras (`limpar_buffer`, `limpar_espacos`), bloqueio de `;` e trava contra ids repetidos.
- [x] **Listagem com merge sort recursivo**: Ordena o acervo por **Título** ou **Ano** usando alocação auxiliar na heap.
- [x] **Busca case-insensitive**: Correspondência parcial de substrings por **Título**, **Autor** e **Categoria**.
- [x] **Remoção sem lacunas**: Remove registros por id e desloca os elementos restantes para a esquerda para reorganizar o vetor.
- [x] **Persistência em texto**: Leitura e escrita com separação por `;` (`ID;Titulo;Autor;Ano;Categoria`), incluindo base inicial de teste com 24 livros.
- [x] **Persistência em binário**: Leitura e escrita direta dos livros com `fwrite` e `fread`, carregamento automático na inicialização e opção de salvar antes de encerrar.
- [x] **Relatórios e exportação CSV**: Total de livros, obra mais antiga e mais recente, agrupamento automático por categoria com `calloc` e exportação para `data/relatorio.csv` com UTF-8.
- [x] **Interface e UTF-8 multiplataforma**: Configuração de terminal para windows e linux e banner ASCII carregado de `data/title.txt`.
- [x] **Sistema de login**: Autenticação de usuários na inicialização através do arquivo (`data/usuarios.bin`).

---

## Arquitetura do Projeto

```text
library-management-system/
├── include/               
│   ├── livro.h            #struct livro, buscas case-insensitive e relatórios
│   ├── vetor.h            #struct VetorLivros, alocação dinâmica e merge sort
│   ├── arquivo.h          #macros de caminhos, struct Usuario e protótipos de e/s
│   └── utils.h            #limpeza de buffer e espaços e validação segura de entrada
│
├── src/                   
│   ├── main.c             #configuração utf-8, login, carregamento inicial e menu
│   ├── livro.c            #manipulação de livros, buscas utf-8 e relatórios
│   ├── vetor.c            #gerenciamento de memória, remoção e merge sort
│   ├── arquivo.c          #persistência, exportação csv e autenticação
│   └── utils.c             #limpeza e pausa de tela e leitura segura
│
├── data/                  
│   ├── title.txt          #banner ASCII de inicialização
│   ├── livros.txt         #base de dados em texto
│   ├── livros.dat         #base de dados em binário
│   └── relatorio.csv      #relatório exportado com utf-8
│
├── Makefile               #regras de compilação e limpeza multiplataforma
└── README.md              #documentação e instruções de execução
```

---

## Menu Principal

| Opção | Funcionalidade | Detalhes de Implementação |
| :---: | :--- | :---: |
| **`[1]`** | **Cadastrar livro** | Lê os campos, valida entradas e bloqueia ids duplicados
| **`[2]`** | **Listar livros** | Ordena via **merge sort recursivo** por título ou ano
| **`[3]`** | **Buscar livros** | Busca parcial *case-insensitive*
| **`[4]`** | **Remover livro por ID** | Remove o registro pelo id e reorganiza o vetor
| **`[5]`** | **Salvar em texto** | Exporta o acervo para `data/livros.txt`
| **`[6]`** | **Salvar em binário** | Grava o array de structs em `data/livros.dat`
| **`[7]`** | **Carregar de texto** | Substitui o acervo com segurança a partir de `data/livros.txt`
| **`[8]`** | **Carregar binário** | Substitui o acervo com segurança a partir de `data/livros.dat`
| **`[9]`** | **Gerar relatório** | Exibe estatísticas no terminal e pergunta se quer exportar para `data/relatorio.csv`
| **`[0]`** | **Sair** | Pergunta se quer salvar antes de liberar a memória

---

## Autores

Desenvolvido colaborativamente para **Programação de Computadores I**:

* **Vinícius ([@vinicius133](https://github.com/vinicius133))** — Loop principal e configuração utf-8 (`main`), utilitários de entrada e buffer (`utils`), persistência, exportação csv e autenticação (`arquivo`), `Makefile` e `README.md`.
* **José ([@Devze2612](https://github.com/Devze2612))** — Struct e exibição de livros, filtros de busca e relatórios (`livro`), vetor dinâmico e merge sort (`vetor`).
