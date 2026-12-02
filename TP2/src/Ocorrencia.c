#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/Ocorrencia.h"

void inicializar_lista_ocorrencias(controle_lista_ocr_t *ocrs)
{
    ocrs -> primeiro = NULL;
    ocrs -> ultimo = NULL;
}

ocr_t cadastrarOcr(ocr_t *aux)
{
    int verif_tipo = 0, verif_data = 0;

    do{
        aux->codigo = codigo;
        aux->status = 0;
        aux->codigo_via = 0;
        //-------cadastro
        verif_tipo = 0, verif_data = 0;

        aux->codigo = codigo;
        printf("Código..............: %02i", qtd_ocr);

        printf("\n-->Assalto, latrocínio, roubo, furto, acidente de trânsito, estupro, estorção.<--\n");
        printf("Crime cometido......:");
        fgets(aux->tipo, T, stdin);
        aux->tipo[strlen(aux->tipo)-1] = '\0';
        minusculo(aux->tipo);

        printf("dia/mês/ano.........:");
        scanf("%d/%d/%d", &aux->data.dia, &aux->data.mes, &aux->data.ano);
        getchar();

        printf("Nome completo do registrante....:");
        fgets(aux->nome, T, stdin); 
        aux->nome[strlen(aux->nome) -1] = '\0';


        //---------------VERIFICACAO
        if(!strcmp(aux->tipo, "assalto") ||
            !strcmp(aux->tipo, "latrocínio") ||
            !strcmp(aux->tipo, "roubo") ||
            !strcmp(aux->tipo, "furto") ||
            !strcmp(aux->tipo, "acidente de trânsito") ||
            !strcmp(aux->tipo, "estupro") ||
            !strcmp(aux->tipo, "estorção")){
            verif_tipo = 1;
        } if(!verif_tipo){
            printf("Erro no crime cometido. Tente novamente!\n");
        }

        verif_data = verificacao_data(aux->data.dia, aux->data.mes, aux->data.ano);

        if(!verif_data){
            printf("Erro no campus da data. Tente novamente!\n");
        }
    } while (!verif_tipo || !verif_data);

    return aux;
}

node_ocr_t *criar_novo_node_ocr(ocr_t ocr)
{
    node_ocr_t *novo_node = NULL;

    novo_node = (node_ocr_t*)malloc(sizeof(node_ocr_t));

    if(!novo_node) return NULL;

    novo_node -> ocr = infos;
    novo_node -> prox = NULL;

    return novo_node;
}

void inserir_node_lista_ocr(controle_lista_ocr_t *ctrl, node_ocr_t *node)
{
    if(!ctrl->primeiro && !ctrl->ultimo){
        ctrl->primeiro = ctrl->ultimo = node;
    } else {
        ctrl->ultimo->prox = node;
        ctrl->ultimo = node;
    }
}

#if 0

void listarOcr(void)
{
    for(int i=0; i < qtd_ocr; i++){
        imprimirOcr(ocr[i]);
    }
}

void atendidas(void)
{
    for(int i=0; i < qtd_ocr; i++){
        if(ocr[i].status){
            imprimirOcr(ocr[i]);
        }
    }
}

void pendentes(void)
{
    for(int i=0; i < qtd_ocr; i++){
        if(ocr[i].status == 0){
            imprimirOcr(ocr[i]);
        }
    }
}

void por_codigo(void)
{
    int teste = 0, encontrou = 0;

    printf("Qual ocorrência você quer verificar (Por código)?\n");
    printf("-->");
    scanf("%i", &teste);

    for(int i=0; i<qtd_ocr; i++){
        if(ocr[i].codigo == teste){
            imprimirOcr(ocr[i]);
            encontrou = 1;
        }
    } if(!encontrou){
        printf("Nenhuma ocorrência encontrada!\n");
    }
}

//Consulta ocorrência por tipo
void por_tipo(void)
{
    string teste;
    int encontrou = 0;

    printf("Qual o tipo de ocorrência você quer verificar?\n");
    printf("-->");
    fgets(teste, T, stdin);
    minusculo(teste);
    teste[strlen(teste)-1] = '\0';

    for(int i=0; i < qtd_ocr; i++){
        if(!strcmp(teste, ocr[i].tipo)){
            imprimirOcr(ocr[i]);
            encontrou = 1;
        }
    } if(!encontrou){
        printf("Nenhuma ocorrência encontrada!\n");
    }
}

#endif