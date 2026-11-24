#include <stdio.h>
#include "../include/Menus.h"

int menu(void){

    int opc=0;

    printf("\n\n|========================|\n");
    printf("|=====MENU PRINCIPAL=====|\n");
    printf("|========================|\n");
    printf("1. Cadastro de frota.\n");
    printf("2. Cadastro de ocorrencias.\n");
    printf("3. Atendimento a ocorrencia.\n");
    printf("0. Sair.\n");
    printf("-->");
    scanf("%i", &opc);
    getchar();

    return opc;
}

int menu1(void){

    int opc=0;

    printf("\n\n|=======================|\n");
    printf("|===Cadastro de frota===|\n");
    printf("|=======================|\n");
    printf("1. Incluir nova viatura.\n");
    printf("2. Listar todas as viaturas.\n");
    printf("3. Listar viaturas ativas.\n");
    printf("4. Listar viaturas por modelo.\n");
    printf("5. Dar baixa em uma viatura.\n");
    printf("6. Consultar viatura pelo código.\n");
    printf("0. Sair.\n");
    printf("-->");
    scanf("%i", &opc);
    getchar();

    return opc;
}

int menu2(void){

    int opc=0;

    printf("\n\n|=============================|\n");
    printf("|===Cadastro de ocorrências===|\n");
    printf("|=============================|\n");
    printf("1. Incluir nova ocorrência.\n");
    printf("2. Listar todas as ocorrências.\n");
    printf("3. Listar ocorrências atendidas.\n");
    printf("4. Listar ocorrências pendentes.\n");
    printf("5. Consultar ocorrência por código.\n");
    printf("6. Consulta ocorrência por tipo.\n");
    printf("0. Sair.\n");
    printf("-->");
    scanf("%i", &opc);
    getchar();

    return opc;
}

int menu3(void){

    int opc=0;

    printf("\n\n|===============================|\n");
    printf("|===Atendimento de ocorrência===|\n");
    printf("|===============================|\n");
    printf("1. Atender uma ocorrência pendente.\n");
    printf("2. Listar ocorrências atendidas por uma determinada viatura.\n");
    printf("3. Listar ocorrências atendidas por tipo.\n");
    printf("4. Listar ocorrências atendidas por intervalo de data.\n");
    printf("0. Sair.\n");   
    printf("-->");
    scanf("%i", &opc);
    getchar();

    return opc;
}
