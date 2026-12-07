
CC = gcc
FLAGS = -Wall -Wextra -g
CLEAR = rm -f
MKDIR = mkdir -p
SRC = ./src/
INCLUDE = ./include/
OBJETOS = ./objs/
NAME = teste

all: $(SRC)main.c $(OBJETOS)viatura.o $(OBJETOS)ocorrencia.o $(OBJETOS)atendimento.o $(OBJETOS)gerais.o $(OBJETOS)menus.o $(OBJETOS)arquivos.o
	$(CC) $(FLAGS) $(SRC)main.c $(OBJETOS)viatura.o $(OBJETOS)ocorrencia.o $(OBJETOS)atendimento.o $(OBJETOS)gerais.o $(OBJETOS)menus.o $(OBJETOS)arquivos.o -o $(NAME)

$(OBJETOS)viatura.o: $(SRC)Viatura.c $(INCLUDE)Viatura.h $(INCLUDE)Gerais.h $(INCLUDE)Tipos.h
	$(MKDIR) $(OBJETOS)
	$(CC) $(FLAGS) -c $(SRC)Viatura.c -o $(OBJETOS)viatura.o

$(OBJETOS)ocorrencia.o: $(SRC)Ocorrencia.c $(INCLUDE)Ocorrencia.h $(INCLUDE)Gerais.h $(INCLUDE)Tipos.h
	$(MKDIR) $(OBJETOS)
	$(CC) $(FLAGS) -c $(SRC)Ocorrencia.c -o $(OBJETOS)ocorrencia.o

$(OBJETOS)atendimento.o: $(SRC)Atendimento.c $(INCLUDE)Atendimento.h $(INCLUDE)Tipos.h
	$(MKDIR) $(OBJETOS)
	$(CC) $(FLAGS) -c $(SRC)Atendimento.c -o $(OBJETOS)atendimento.o

$(OBJETOS)gerais.o: $(SRC)Gerais.c $(INCLUDE)Gerais.h $(INCLUDE)Tipos.h
	$(MKDIR) $(OBJETOS)
	$(CC) $(FLAGS) -c $(SRC)Gerais.c -o $(OBJETOS)gerais.o

$(OBJETOS)menus.o: $(SRC)Menus.c $(INCLUDE)Menus.h
	$(MKDIR) $(OBJETOS)
	$(CC) $(FLAGS) -c $(SRC)Menus.c -o $(OBJETOS)menus.o

$(OBJETOS)arquivos.o: $(SRC)Arquivos.c $(INCLUDE)Arquivos.h $(INCLUDE)Tipos.h $(INCLUDE)Viatura.h $(INCLUDE)Ocorrencia.h
	$(MKDIR) $(OBJETOS)
	$(CC) $(FLAGS) -c $(SRC)Arquivos.c -o $(OBJETOS)arquivos.o

REMOVER:
	$(CLEAR) $(OBJETOS)*.o $(NAME)