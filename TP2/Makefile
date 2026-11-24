
CC = gcc
FLAGS = -Wall
CLEAR = rm -f
SRC = ./src/
INCLUDE = ./include/
OBJETOS = ./objs/
NAME = teste

all: $(SRC)main.c viatura.o ocorrencia.o atendimento.o gerais.o menus.o
	$(CC) $(FLAGS) $(SRC)main.c $(OBJETOS)viatura.o $(OBJETOS)ocorrencia.o $(OBJETOS)atendimento.o $(OBJETOS)gerais.o $(OBJETOS)menus.o -o $(NAME)

viatura.o: $(SRC)Viatura.c $(INCLUDE)Viatura.h
	$(CC) $(FLAGS) -c $(SRC)Viatura.c -o $(OBJETOS)viatura.o

ocorrencia.o: $(SRC)Ocorrencia.c $(INCLUDE)Ocorrencia.h
	$(CC) $(FLAGS) -c $(SRC)Ocorrencia.c -o $(OBJETOS)ocorrencia.o

atendimento.o: $(SRC)Atendimento.c $(INCLUDE)Atendimento.h
	$(CC) $(FLAGS) -c $(SRC)Atendimento.c -o $(OBJETOS)atendimento.o

gerais.o: $(SRC)Gerais.c $(INCLUDE)Gerais.h
	$(CC) $(FLAGS) -c $(SRC)Gerais.c -o $(OBJETOS)gerais.o

menus.o: $(SRC)Menus.c $(INCLUDE)Menus.h
	$(CC) $(FLAGS) -c $(SRC)Menus.c -o $(OBJETOS)menus.o

REMOVER:
	$(CLEAR) $(OBJETOS)*.o $(NAME)