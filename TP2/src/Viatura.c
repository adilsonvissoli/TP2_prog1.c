#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/Viatura.h"
#include "../include/Gerais.h"


void inicializar_lista_viaturas(controle_lista_via_t *vias)
{
    vias -> primeiro = NULL;
    vias -> ultimo = NULL;
    vias -> qtd_via = 0;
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
    node_via_t *p;

    if(!inicio){
        printf("Nenhuma viatura cadastrada!");
        return;
    }

    for(p = inicio; p != NULL; p = p->prox){
        imprimirVia(&p->infos);
    }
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
    int encontrou = 0;

    for(p = inicio; p != NULL; p = p -> prox){
        if(p->infos.situacao ){
            imprimirVia(&p->infos);
            encontrou = 1;
        }
    } if (!encontrou){
        printf("Nenhuma viatura está ativa!\n");
    }

    return encontrou;
}

void via_modelo(node_via_t *inicio)
{
    node_via_t *p;
    string teste;
    int encontrou =0;

    printf("Qual é o modelo que você deseja consultar?\n");
    printf("-->");
    fgets(teste, T, stdin);
    teste[strlen(teste)-1]='\0';

    for(p = inicio; p != NULL; p = p -> prox){
        if(!strcmp(p->infos.modelo, teste)){
            imprimirVia(&p->infos);
            encontrou = 1;
        }
    } if(!encontrou){
        printf("Não há nenhuma viatura desse modelo cadastrada!\n");
    }
}

void via_baixa(node_via_t *inicio)
{
    node_via_t *aux;
    u_int codigo;
    int baixa;
    int encontrou_codigo=0;
    
    if(via_ativas(!inicio)){
        return;
    }

    printf("\nPara dar baixa em uma viatura, veja as opções de baixa e indique-a pelo seu código\n");
    printf("-->");
    scanf("%i", &baixa);
    getchar();

    aux = buscarVia(inicio, codigo);

    if (!aux) {
        printf("Não há nenhuma viatura de código %u cadastrada!\n", codigo);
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

    p = buscarVia(inicio, verificacao);

    if (!p) {
        printf("Viatura não existente!\n");
    } else {
        imprimirVia(&p->infos);
    }
}
