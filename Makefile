#checa se tá rodando no windows
ifeq ($(OS),Windows_NT)
	EXEC = bibliotecalms.exe
# função de apagar utilizando powershell para maior versatilidade
#noprofile faz o powershell abrir sem carregar as configs do usuario, remove-item remove arquivos, -force força a deleção
# erroraction silentlycontinue ignora erro por exemplo quando os .o nao existem, write-host imprime a msg
	CLEAN = powershell -NoProfile -Command 'Remove-Item -Force -ErrorAction SilentlyContinue src/main.o, src/utils.o, src/vetor.o, src/livro.o, src/arquivo.o, bibliotecalms.exe; Write-Host "Limpeza concluida."'
# em caso de linux, macOS, etc
else
	EXEC = bibliotecalms
#rm pra removevr, -f pra forçar, echo pra printar a msg
	CLEAN = rm -f $(OBJS) $(EXEC) && echo "Arquivos temporarios removidos."
endif

# define o compilador gcc
CC = gcc
# ativa avisos rigorosos e aponta a pasta de .h
CFLAGS = -Wall -Wextra -Iinclude

# lista dos arquivos objeto
OBJS = src/main.o src/utils.o src/vetor.o src/livro.o src/arquivo.o

all: $(EXEC) 

#  junta todos os .o no executável final
$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $(EXEC)

# compilação individual de cada arquivo objeto
src/main.o: src/main.c include/utils.h include/vetor.h include/livro.h include/arquivo.h
	$(CC) $(CFLAGS) -c src/main.c -o src/main.o

src/utils.o: src/utils.c include/utils.h
	$(CC) $(CFLAGS) -c src/utils.c -o src/utils.o

src/vetor.o: src/vetor.c include/vetor.h include/livro.h
	$(CC) $(CFLAGS) -c src/vetor.c -o src/vetor.o

src/livro.o: src/livro.c include/livro.h include/vetor.h
	$(CC) $(CFLAGS) -c src/livro.c -o src/livro.o

src/arquivo.o: src/arquivo.c include/arquivo.h include/vetor.h include/livro.h include/utils.h
	$(CC) $(CFLAGS) -c src/arquivo.c -o src/arquivo.o

# declara all e clean como alvos de ação
.PHONY: all clean

#  limpa os arquivos objeto temporários e o executável.
clean:
	@$(CLEAN)
#o @ executa o comando sem aparecer no terminal
