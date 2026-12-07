#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/Ocorrencia.h"
#include "../include/Gerais.h"
#include "../include/Menus.h"

void inicializar_lista_ocorrencias(controle_lista_ocr_t *ocrs)
{
    ocrs -> primeiro = NULL;
    ocrs -> ultimo = NULL;
    ocrs -> qtd_ocr = 0;
}

void liberar_temp_ocr(node_ocr_t *inicio)
{
    node_ocr_t *prox;
    while (inicio) 
    { 
        prox = inicio->prox;
        free(inicio);
        inicio = prox;
    }
}

void cadastrarOcr(ocr_t *aux, u_int codigo)
{
    int verif_tipo = 0, verif_data = 0;

    do{
        aux->codigo = codigo;
        aux->status = 0;
        aux->codigo_via = 0;
        //-------cadastro
        verif_tipo = 0, verif_data = 0;

        aux->codigo = codigo;
        printf("Código..............: %02i", aux->codigo);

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
}

node_ocr_t *criar_novo_node_ocr(ocr_t ocr)
{
    node_ocr_t *novo_node = NULL;

    novo_node = (node_ocr_t*)malloc(sizeof(node_ocr_t));

    if(!novo_node) return NULL;

    novo_node -> infos = ocr;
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
    ctrl->qtd_ocr++;
}

void listarOcr(node_ocr_t *inicio)
{
    if(!inicio){
        printf("Nenhuma ocorrência cadastrada!");
        return;
    }

    int opc = menu_amostragem();

    switch_ocr(inicio, opc);
}

void liberarOcr(controle_lista_ocr_t *ctrl)
{
    node_ocr_t *p = ctrl->primeiro;
    node_ocr_t *prox;

    while(p != NULL){
        prox = p->prox;
        free(p);
        p = prox;
    }
    ctrl->primeiro = ctrl->ultimo = NULL;
    ctrl->qtd_ocr = 0;
}

u_int proximoCodigoOcr(controle_lista_ocr_t *ctrl)
{
    if(ctrl->ultimo == NULL){   
        return 1;
    }

    return ctrl->ultimo->infos.codigo + 1;
}

node_ocr_t *buscarOcr(node_ocr_t *inicio, int codigo)
{   
    if(inicio == NULL) return NULL;

    if(codigo == inicio->infos.codigo){
        return inicio;
    }

    return buscarOcr(inicio->prox, codigo);
}

void ocr_atendidas(node_ocr_t *inicio)
{
    node_ocr_t *p;
    node_ocr_t *temporario = NULL, *aux_temporario = NULL, *copia = NULL;
    int encontrou = 0;

    for(p = inicio; p != NULL; p = p -> prox){
        if(p->infos.status ){
            copia = criar_novo_node_ocr(p->infos);
            if (!temporario) temporario = aux_temporario = copia;
            else 
            {
                aux_temporario->prox = copia;
                aux_temporario = copia;
            }
            encontrou = 1;
        }
    } if (!encontrou){
        printf("Nenhuma ocorrência está ativa!\n");
        return;
    }

    int opc = menu_amostragem();
    switch_ocr(temporario, opc);

    liberar_temp_ocr(temporario);
    return;
}

void ocr_pendentes(node_ocr_t *inicio)
{
    node_ocr_t *p;
    node_ocr_t *temporario = NULL, *aux_temporario = NULL, *copia = NULL;
    int encontrou = 0;

    for(p = inicio; p != NULL; p = p -> prox){
        if(!p->infos.status ){
            copia = criar_novo_node_ocr(p->infos);
            if (!temporario) temporario = aux_temporario = copia;
            else 
            {
                aux_temporario->prox = copia;
                aux_temporario = copia;
            }
            encontrou = 1;
        }
    } if (!encontrou){
        printf("Nenhuma ocorrência está pendente\n");
        return;
    }

    int opc = menu_amostragem();
    switch_ocr(temporario, opc);

    liberar_temp_ocr(temporario);
    return;
}

void ocr_por_codigo(node_ocr_t *inicio)
{
    node_ocr_t *aux;
    int teste = 0;

    printf("Qual ocorrência você quer verificar (Por código)?\n");
    printf("-->");
    scanf("%i", &teste);
    getchar();

    aux = buscarOcr(inicio, teste);

    if (aux == NULL) {
        printf("Nenhuma ocorrência encontrada!\n");
        return;
    } else {
        imprimirOcr(&aux->infos);
    }
}

//Consulta ocorrência por tipo
void ocr_por_tipo(node_ocr_t *inicio)
{
    node_ocr_t *p;
    node_ocr_t *temporario = NULL, *aux_temporario = NULL, *copia = NULL;
    string teste;
    int encontrou = 0;

    printf("Qual o tipo de ocorrência você quer verificar?\n");
    printf("-->");
    fgets(teste, T, stdin);
    minusculo(teste);
    teste[strlen(teste)-1] = '\0';

    for (p = inicio; p != NULL; p = p->prox) {
        if (!strcmp(p->infos.tipo, teste)) {
            copia = criar_novo_node_ocr(p->infos);
            if (!temporario) temporario = aux_temporario = copia;
            else 
            {
                aux_temporario->prox = copia;
                aux_temporario = copia;
            }
            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("Nenhuma ocorrência encontrada!\n");
    }

    int opc = menu_amostragem();
    switch_ocr(temporario, opc);

    liberar_temp_ocr(temporario);
    return;
}

void excluir_ocr(controle_lista_ocr_t *ctrl)
{
    
    node_ocr_t *atual = ctrl->primeiro;
    node_ocr_t *anterior = NULL;
    int codigo;

    printf("Qual o código da ocorrência que deseja excluir?\n");
    printf("-->");
    scanf("%i", &codigo);
    getchar();

    while (atual != NULL && atual->infos.codigo != codigo) {
        anterior = atual;
        atual = atual->prox;
    }

    if (!atual) {
        printf("Ocorrência não encontrada!\n");
        return;
    }

    if (!anterior) {
        ctrl->primeiro = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }

    if (ctrl->ultimo == atual) {
        ctrl->ultimo = anterior;
    }

    free(atual);
    ctrl->qtd_ocr--;

    printf("Ocorrência excluida");
}