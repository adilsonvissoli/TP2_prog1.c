CC = gcc

all: main.o Viatura.o Ocorrencia.o Atendimento.o Gerais.o
	$(CC) main.o Viatura.o Ocorrencia.o Atendimento.o Gerais.o -o main

main.o: main.c 
	$(CC) -c main.c 

Viatura.o: Viatura.c 
	$(CC) -c Viatura.c 

Ocorrencia.o: Ocorrencia.c
	$(CC) -c Ocorrencia.c 

Atendimento.o: Atendimento.c 
	$(CC) -c Atendimento.c 

Gerais.o: Gerais.c 
	$(CC) -c Gerais.c

clear:
	rm -f *.o main