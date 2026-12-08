# 📚 Sistema de Gerenciamento de Biblioteca (LMS)

<p align="left">
  <img src="https://img.shields.io/badge/Linguagem-C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C Badge">
  <img src="https://img.shields.io/badge/Build-Makefile-427819?style=for-the-badge&logo=gnu-make&logoColor=white" alt="Makefile Badge">
  <img src="https://img.shields.io/badge/Plataforma-Windows%20%7C%20Linux-purple?style=for-the-badge" alt="Platform Badge">
  <img src="https://img.shields.io/badge/Status-Em%20Desenvolvimento-yellow?style=for-the-badge" alt="Status Badge">
</p>

> **Projeto Final de Programação de Computadores I**  
> **Sistema de Gerenciamento de Biblioteca** modular escrito em C, com alocação dinâmica na heap, merge sort recursivo, limpeza de entradas e persistência em arquivos em texto e em binário em uma interface de linha de comando com suporte a UTF-8.
---
> [!NOTE]
> **Repositório:** https://github.com/vinicius133/library-management-system


## Compilação e Execução

```bash
make                   # Compila o projeto

./bibliotecalms        # Linux / macOS (ou 'bibliotecalms.exe' no Windows)

make clean             # Remove binários e arquivos objeto
```
---

## Funcionalidades

- [x] **UTF-8 Multiplataforma**: Configuração de codificação de console para Windows (`SetConsoleCP`) e Linux (`setlocale`).
- [x] **Vetor Dinâmico (`VetorLivros`)**: Capacidade inicial de 10 elementos (`malloc`), redimensionamento automático via `realloc` e liberação segura (`free`).
- [x] **Interface CLI Personalizada**: Menu em caixa Unicode com banner ASCII carregado em tempo de execução (`data/title.txt`).
- [x] **Sanitização de Entrada**: Leitores seguros (`ler_string`, `ler_inteiro`) com limpeza de buffer/espaços (`limpar_buffer`, `limpar_espacos`), bloqueio de `;` e trava contra IDs duplicados.
- [x] **Merge Sort Recursivo (`O(n log n)`)**: Ordena o acervo por **Título** ou **Ano** utilizando buffers temporários na heap.
- [x] **Busca Case-Insensitive**: Correspondência parcial de substrings (`tolower` + `strstr`) por **Título**, **Autor** e **Categoria**.
- [x] **Remoção Sem Lacunas**: Remove registros por ID e desloca os elementos restantes à esquerda.
- [x] **Persistência em Texto (`livros.txt`)**: Leitura e escrita delimitadas por ponto e vírgula (`;`) via `strtok` (compatível com `\r\n` e `\n`).
- [x] **Persistência em Binário (`livros.dat`)**: Serialização direta de structs (`fwrite` / `fread`) com carregamento automático ao iniciar.
- [x] **Relatórios e Exportação CSV**: Contagem total, livro mais antigo/recente, distribuição por categoria (`calloc`) e exportação para `data/relatorio.csv` com BOM UTF-8.
- [ ] **Recursos Bônus**: Sistema de login de usuários (`usuarios.txt`).

---

## Arquitetura do Projeto

```text
library-management-system/
├── include/               
│   ├── livro.h            # Struct livro (id, titulo, autor, ano, categoria) e exibição
│   ├── vetor.h            # Vetor dinâmico, buscas, Merge Sort e relatórios
│   ├── arquivo.h          # Macros de caminhos e protótipos de persistência/CSV
│   └── util.h             # Limpeza de buffer/espaços e validação segura de entrada
├── src/                   
│   ├── main.c             # Configuração UTF-8, carregamento inicial e loop principal
│   ├── livro.c            # Construtor de livro e impressão formatada
│   ├── vetor.c            # Gerenciamento de memória, buscas e Merge Sort
│   ├── arquivo.c          # Leitura/escrita em .txt, .dat e exportação .csv
│   └── util.c             # Limpeza/pausa de tela multiplataforma e leitura segura
├── data/                  
│   ├── title.txt          # Banner ASCII de inicialização
│   ├── livros.txt         # Base de dados em texto (ID;Título;Autor;Ano;Categoria)
│   ├── livros.dat         # Base de dados em binário
│   └── relatorio.csv      # Relatório estatístico exportado (UTF-8 BOM)
├── Makefile               # Regras de compilação e limpeza multiplataforma
└── README.md              # Documentação
```

> [!NOTE]
> **Formato do Banco de Texto (`data/livros.txt`):** `1;Crime e Castigo;Fiódor Dostoiévski;1866;Romance Psicológico`

---

## Visão Geral do Menu Principal

| Opção | Funcionalidade | Detalhes de Implementação | Status |
| :---: | :--- | :--- | :---: |
| **`[1]`** | **Cadastrar livro** | Lê os campos, valida entradas e bloqueia IDs duplicados | ✅ |
| **`[2]`** | **Listar livros** | Ordena via **Merge Sort** recursivo por Título (A–Z) ou Ano | ✅ |
| **`[3]`** | **Buscar livros** | Busca parcial *case-insensitive* (Título, Autor ou Categoria) | ✅ |
| **`[4]`** | **Remover livro por ID** | Remove o registro pelo ID e reorganiza o vetor | ✅ |
| **`[5]`** | **Salvar em texto** | Exporta o acervo atual para `data/livros.txt` | ✅ |
| **`[6]`** | **Salvar em binário** | Grava o array de structs diretamente em `data/livros.dat` | ✅ |
| **`[7]`** | **Carregar de texto** | Substitui o acervo com segurança a partir de `data/livros.txt` | ✅ |
| **`[8]`** | **Carregar binário** | Substitui o acervo com segurança a partir de `data/livros.dat` | ✅ |
| **`[9]`** | **Gerar relatório** | Exibe estatísticas no terminal e permite exportar para `data/relatorio.csv` | ✅ |
| **`[0]`** | **Sair** | Pergunta se deseja salvar antes de liberar a memória (`liberar`) | ✅ |

---

## Autores

Desenvolvido colaborativamente para **Programação de Computadores I**:

* **Vinícius ([@vinicius133](https://github.com/vinicius133))** — Loop principal e configuração UTF-8 (`main`), utilitários de entrada/buffer (`util`), persistência e exportação CSV (`arquivo`) e `Makefile`.
* **José ([@Devze2612](https://github.com/Devze2612))** — Struct e exibição de livros (`livro`), vetor dinâmico (`vetor`), Merge Sort, filtros de busca e relatórios.
