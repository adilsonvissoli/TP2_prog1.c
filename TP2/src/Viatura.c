#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/Viatura.h"
#include "../include/Ocorrencia.h"
#include "../include/Gerais.h"
#include "../include/Arquivos.h"
#include "../include/Menus.h"


void inicializar_lista_viaturas(controle_lista_via_t *vias)
{
    vias -> primeiro = NULL;
    vias -> ultimo = NULL;
    vias -> qtd_via = 0;
}

void liberar_temp_via(node_via_t *inicio)
{
    node_via_t *prox;
    while (inicio) 
    { 
        prox = inicio->prox;
        free(inicio);
        inicio = prox;
    }
}

void cadastrarVia(via_t *aux, u_int codigo)
{
    int verif_tipo=0, verif_producao=0, verif_valor=0, verif_situacao=0;
    aux->codigo = codigo;
    do{
        //---------cadastro
        verif_tipo=0, verif_producao=0, verif_valor=0, verif_situacao=0;
        printf("\nCódigo..............:%02i\n", aux->codigo);
        
        printf("Tipo................:");
        fgets(aux->tipo, T, stdin);
        aux->tipo[strlen(aux->tipo)-1] = '\0';
        minusculo(aux->tipo);

        printf("Fabricante..........:");
        fgets(aux->fabricante, T, stdin);
        aux->fabricante[strlen(aux->fabricante)-1] = '\0';
        minusculo(aux->fabricante);

        printf("Modelo..............:");
        fgets(aux->modelo, T, stdin);
        aux->modelo[strlen(aux->modelo)-1] = '\0';
        minusculo(aux->modelo);

        printf("Ano de produção.....:");
        scanf("%i", &aux->producao);
        getchar();
        printf("valor...............:");
        scanf("%f", &aux->valor);
        getchar();

        printf("Ativa --> 1 // Parada --> 0\n");
        printf("Situação............:");
        scanf("%i", &aux->situacao);
        getchar();

        //----------------VERIFICAÇÕES
        //se nn for moto nem carro
        if(!strcmp(aux->tipo, "carro") || !strcmp(aux->tipo, "moto")){
            verif_tipo = 1;
        } if(!verif_tipo){
            printf("Erro no tipo. Digite novamente!\n");
        }
        //muito extremo
        if(aux->producao > 1800 && aux->producao <= 2027){
            verif_producao = 1;
        } if(!verif_producao){
            printf("Erro no ano de produção. Tente novamente!\n");
        }
        //entre cem milhoes e 1
        if(aux->valor > 0 && aux->valor <= 100000000){
            verif_valor = 1;
        } if(!verif_valor){
            printf("Erro no valor. Tente novamente!\n");
        }
        // 0 ou 1
        if(aux->situacao == 0 || aux->situacao == 1){
            verif_situacao = 1;
        } if(!verif_situacao){
            printf("Erro na situação. Tente novamente!\n");
        }
    } while (!verif_tipo || !verif_producao || !verif_valor || !verif_situacao);

}

node_via_t *criar_novo_node_via(via_t via)
{
    node_via_t *novo_node = NULL;

    novo_node = (node_via_t*)malloc(sizeof(node_via_t));

    if(!novo_node) return NULL;


    novo_node -> infos = via;
    novo_node -> prox = NULL;

    return novo_node;
}

void inserir_node_lista_via(controle_lista_via_t *ctrl, node_via_t *node)
{
    if(!ctrl->primeiro && !ctrl->ultimo){
        ctrl->primeiro = ctrl->ultimo = node;
    } else {
        ctrl->ultimo->prox = node;
        ctrl->ultimo = node;
    }
    ctrl->qtd_via++;
}

void listarVia(node_via_t *inicio)
{
    if(!inicio){
        printf("Nenhuma viatura cadastrada!");
        return;
    }
    int opc = menu_amostragem();

    switch_via(inicio, opc);
}

void liberarVia(controle_lista_via_t *ctrl)
{
    node_via_t *p = ctrl->primeiro;
    node_via_t *prox;

    while(p != NULL){
        prox = p->prox;
        free(p);
        p = prox;
    }
    ctrl->primeiro = ctrl->ultimo = NULL;
    ctrl->qtd_via = 0;
}

u_int proximoCodigoVia(controle_lista_via_t *ctrl)
{
    if(ctrl->ultimo == NULL){
        return 1;
    }

    return ctrl->ultimo->infos.codigo + 1;
}

node_via_t *buscarVia(node_via_t *inicio, u_int codigo)
{   
    if(inicio == NULL) return NULL;

    if(codigo == inicio->infos.codigo){
        return inicio;
    }

    return buscarVia(inicio->prox, codigo);
}


int via_ativas(node_via_t *inicio)
{
    node_via_t *p;
    node_via_t *temporario = NULL, *aux_temporario = NULL, *copia = NULL;
    int encontrou = 0;

    for(p = inicio; p; p = p -> prox){
        if(p->infos.situacao ){
            copia = criar_novo_node_via(p->infos);
            if (!temporario) temporario = aux_temporario = copia;
            else 
            {
                aux_temporario->prox = copia;
                aux_temporario = copia;
            }

            encontrou = 1;
        }
    } if (!encontrou){
        printf("Nenhuma viatura está ativa!\n");
        return 0;
    }

    int opc = menu_amostragem();
    switch_via(temporario, opc);

    liberar_temp_via(temporario);
    return encontrou;
}

void via_modelo(node_via_t *inicio)
{
    node_via_t *p;
    string teste;
    node_via_t *temporario = NULL, *aux_temporario = NULL, *copia = NULL;
    int encontrou =0;

    printf("Qual é o modelo que você deseja consultar?\n");
    printf("-->");
    fgets(teste, T, stdin);
    minusculo(teste);
    teste[strlen(teste)-1]='\0';

    for(p = inicio; p != NULL; p = p -> prox){
        if(!strcmp(p->infos.modelo, teste)){
            copia = criar_novo_node_via(p->infos);
            if (!temporario) temporario = aux_temporario = copia;
            else 
            {
                aux_temporario->prox = copia;
                aux_temporario = copia;
            }

            encontrou = 1;
        }
    } if(!encontrou){
        printf("Não há nenhuma viatura desse modelo cadastrada!\n");
        return;
    }

    int opc = menu_amostragem();
    switch_via(temporario, opc);

    liberar_temp_via(temporario);
    return;
}

void via_baixa(node_via_t *inicio)
{
    node_via_t *aux, *p;
    int baixa, encontrou = 0;
    
    for (p = inicio; p; p = p->prox) {
        if (p->infos.situacao) 
        { 
            encontrou = 1;
            break;
        }
    } if(!encontrou){
        printf("Nenhuma viatura ativa");
        return; 
    }

    printf("\nPara dar baixa em uma viatura, veja as opções de baixa e indique-a pelo seu código\n");
    printf("-->");
    scanf("%i", &baixa);
    getchar();

    aux = buscarVia(inicio, baixa);

    if (!aux) {
        printf("Não há nenhuma viatura de código %u cadastrada!\n", baixa);
    } else if (!aux->infos.situacao) {
        printf("Essa viatura já está parada!\n");
    } else {
        aux->infos.situacao = 0;
        printf("Baixa realizada com sucesso!\n");
    }
}

void via_verif(node_via_t *inicio)
{
    int verificacao=0;
    node_via_t *p;

    printf("\nQual viatura você está buscando (por código)?\n");
    printf("-->");
    scanf("%i", &verificacao);
    getchar();

    p = buscarVia(inicio, verificacao);

    if (!p) {
        printf("Viatura não existente!\n");
    } else {
        imprimirVia(&p->infos);
    }
}

void excluir_via(controle_lista_via_t *ctrl_via, controle_lista_ocr_t *ctrl_ocr) 
{

    node_via_t *atual_via = ctrl_via->primeiro;
    node_via_t *anterior_via = NULL;
    node_ocr_t *atual_ocr;
    node_ocr_t *anterior_ocr = NULL;
    node_ocr_t *apagar;
    u_int codigo;
    int removidas = 0;

    printf("Qual o código da viatura que deseja excluir?\n");
    printf("-->");
    scanf("%u", &codigo);
    getchar();

    while (atual_via != NULL && atual_via->infos.codigo != codigo) {
        anterior_via = atual_via;
        atual_via = atual_via->prox;
    }

    if (atual_via == NULL) {
        printf("Viatura não encontrada!\n");
        return;
    }

    atual_ocr = ctrl_ocr->primeiro;

    while (atual_ocr != NULL) {
        if (atual_ocr->infos.codigo_via == (int)codigo) {
            apagar = atual_ocr;
            atual_ocr = atual_ocr->prox;          

            if (anterior_ocr == NULL) {
                ctrl_ocr->primeiro = atual_ocr;
            } else {
                anterior_ocr->prox = atual_ocr;
            }

            if (ctrl_ocr->ultimo == apagar) {
                ctrl_ocr->ultimo = anterior_ocr;
            }

            free(apagar);
            ctrl_ocr->qtd_ocr--;
            removidas++;
        } else {
            anterior_ocr = atual_ocr;
            atual_ocr = atual_ocr->prox;
        }
    }

    if (anterior_via == NULL) {
        ctrl_via->primeiro = atual_via->prox;
    } else {
        anterior_via->prox = atual_via->prox;
    }

    if (ctrl_via->ultimo == atual_via) {
        ctrl_via->ultimo = anterior_via;
    }

    free(atual_via);
    ctrl_via->qtd_via--;

    printf("Viatura excluida\n");
    if (removidas > 0) {
        printf("%d ocorrências excluidas junto\n", removidas);
    }
}