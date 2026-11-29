# 📚 Library Management System (LMS)

<p align="left">
  <img src="https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C Badge">
  <img src="https://img.shields.io/badge/Build-Makefile-427819?style=for-the-badge&logo=gnu-make&logoColor=white" alt="Makefile Badge">
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-purple?style=for-the-badge" alt="Platform Badge">
  <img src="https://img.shields.io/badge/Status-In%20Development-yellow?style=for-the-badge" alt="Status Badge">
</p>

> **Final Capstone Project | Computer Programming I**  
> Modular terminal-based **Library Management System** written in C, featuring dynamic heap allocation, recursive Merge Sort, input sanitization, and file persistence in a cross-platform UTF-8 CLI.

---

## ✨ Feature Roadmap

- [x] **Cross-Platform UTF-8**: Console encoding setup for Windows (`SetConsoleCP`) and Linux (`setlocale`).
- [x] **Dynamic Array (`VetorLivros`)**: Initial capacity of 10 (`malloc`), auto-doubling via `realloc`, and safe cleanup (`free`).
- [x] **Custom CLI & Splash Banner**: Box-drawn terminal UI with runtime ASCII header (`data/title.txt`).
- [x] **Input Sanitization**: Safe readers (`ler_string`, `ler_inteiro`) with buffer/whitespace cleanup (`limpar_buffer`, `limpar_espacos`) and duplicate ID blocking.
- [x] **Recursive Merge Sort (`O(n log n)`)**: Sorts catalog by **Title** (`strcmp`) or **Year** using temporary heap buffers.
- [x] **Case-Insensitive Search**: Substring matching (`tolower` + `strstr`) across **Title**, **Author**, and **Category**.
- [x] **Gap-Free Removal**: Deletes records by ID and shifts remaining elements left.
- [x] **Text Persistence (`livros.txt`)**: Semicolon-delimited (`;`) parsing via `strtok` (supports `\r\n` and `\n`).
- [x] **Collection Reports**: Total count, oldest/newest books, and per-category breakdown (`calloc`).
- [x] **Binary Persistence (`livros.dat`)**: Direct memory dump/load (`fwrite` / `fread`).
- [ ] **Bonus Enhancements**: User login (`usuarios.txt`) and `.csv` report export.

---

## 🚀 Compilation & Execution

```bash
make                   # Compile

./bibliotecalms        # Linux / macOS or 'bibliotecalms.exe' on windows

make clean             # Remove binaries and object files
```

---

## 🏗️ Project Architecture

```text
library-management-system/
├── include/               
│   ├── livro.h            # Book struct (id, titulo, autor, ano, categoria) & display
│   ├── vetor.h            # Dynamic vector, search, Merge Sort & reports
│   ├── arquivo.h          # File path macros & persistence prototypes
│   └── util.h             # Buffer/whitespace cleanup & safe input helpers
├── src/                   
│   ├── main.c             # UTF-8 setup, banner loader & main loop
│   ├── livro.c            # Book constructor & formatted card output
│   ├── vetor.c            # Heap management, search & Merge Sort
│   ├── arquivo.c          # Text file reader/writer
│   └── util.c             # Cross-platform clear/pause & input validation
├── data/                  
│   ├── title.txt          # Startup ASCII banner
│   ├── livros.txt         # Text database (ID;Title;Author;Year;Category)
│   └── livros.dat        # Binary database
├── Makefile               # Build & cleanup rules
└── README.md              # Documentation
```

> [!NOTE]
> **Database Format (data/livros.txt):** `1;Crime e Castigo;Fiódor Dostoiévski;1866;Romance Psicológico`

---

## 📋 Main Menu Overview

| Option | Feature | Implementation Details | Status |
| :---: | :--- | :--- | :---: |
| **`[1]`** | **Register Book** | Reads fields and blocks duplicate IDs | ✅ |
| **`[2]`** | **List Books** | Recursive **Merge Sort** by Title (A–Z) or Year | ✅ |
| **`[3]`** | **Search Books** | Case-insensitive partial match (Title, Author, Category) | ✅ |
| **`[4]`** | **Remove Book** | Deletes by ID and shifts elements left | ✅ |
| **`[5]`** | **Save to Text** | Exports catalog to `data/livros.txt` | ✅ |
| **`[6]`** | **Save to Binary** | Exports raw struct array to `data/livros.dat` | ✅ |
| **`[7]`** | **Load from Text** | Resets memory and reloads `data/livros.txt` | ✅ |
| **`[8]`** | **Load from Binary** | Resets memory and reloads `data/livros.dat` | ✅ |
| **`[9]`** | **Generate Reports** | Total count, oldest/newest book, and category breakdown | ✅ |
| **`[10]`** | **Exit** | Prompts to save before freeing memory (`liberar`) | ✅ |

---

## 👥 Authors

Developed collaboratively for **Computer Programming I**:

* **Vinícius ([@vinicius133](https://github.com/vinicius133))** — Main loop & UTF-8 setup (`main`), input/buffer utilities (`util`), persistence (`arquivo`), and `Makefile`.
* **José ([@Devze2612](https://github.com/Devze2612))** — Book struct & display (`livro`), dynamic array (`vetor`), Merge Sort, search filters, and reports.