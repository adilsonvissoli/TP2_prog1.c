#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/Atendimento.h"
#include "../include/Viatura.h"
#include "../include/Ocorrencia.h"
#include "../include/Gerais.h"
#include "../include/Menus.h"

void atendimento(node_via_t *vias, node_ocr_t *ocrs)
{
    node_ocr_t *ocr;
    node_via_t *via;
    int testeOcr = 0, testeVia = 0;

    printf("\n|=====================|\n");
    printf("|=====ATENDIMENTO=====|\n");
    printf("|=====================|\n");
    printf("Qual é o código da ocorrência?\n");
    printf("-->");
    scanf("%i", &testeOcr);
    getchar();
    printf("Qual é o código da viatura responsável pelo atendimento?\n");
    printf("-->");
    scanf("%i", &testeVia);
    getchar();

    ocr = buscarOcr(ocrs, testeOcr);

    if(!ocr){
        printf("Nenhuma ocorrência cadastrada\n");
        return;
    } else if (ocr->infos.status){
        printf("Ocorrência já atendida\n");
        return;
    }

    via = buscarVia(vias, testeVia);

    if(!via){
        printf("Nenhuma viatura cadastrada\n");
        return;
    } else if (!via->infos.situacao) {
        printf("Essa viatura está parada\n");
        return;
    }

    ocr->infos.status = 1;
    ocr->infos.codigo_via = testeVia;
    printf("Atendimento efetuado com sucesso e maestria!\n");
}

void PorVia(node_via_t *vias, node_ocr_t *inicio)
{
    node_ocr_t *p;
    node_ocr_t *temporario = NULL, *aux_temporario = NULL, *copia = NULL;
    node_via_t *aux;
    int teste=0, encontrou=0;

    printf("Qual o código da viatura que você quer ver seus atendimentos?\n");
    printf("-->");
    scanf("%i", &teste);
    getchar();

    aux = buscarVia(vias, teste);

    if(!aux){
        printf("Viatura não encontrada\n");
        return;
    }

    for(p=inicio; p; p = p->prox){
        if(p->infos.status && p->infos.codigo_via == teste){
            copia = criar_novo_node_ocr(p->infos);
            if (!temporario) temporario = aux_temporario = copia;
            else 
            {
                aux_temporario->prox = copia;
                aux_temporario = copia;
            }
            encontrou = 1;
        }
    } if(!encontrou){
        printf("Nenhuma ocorrência atendida por esta viatura\n");
        return;
    }
    
    int opc = menu_amostragem();
    switch_ocr(temporario, opc);

    liberar_temp_ocr(temporario);
    return;
}

//Vou fazer o aux se tornar minusculo e aceitar uma letra de diferença (para passar com diferenças de acentuação)
void PorTipo(node_ocr_t *inicio)
{
    node_ocr_t *p;
    node_ocr_t *temporario = NULL, *aux_temporario = NULL, *copia = NULL;
    string aux;
    int encontrou=0;

    printf("Qual tipo de crime você deseja consultar por?\n");
    printf("-->");
    fgets(aux, T, stdin);
    minusculo(aux);
    aux[strlen(aux)-1] = '\0';

    for(p = inicio; p; p = p -> prox){
        if(!strcmp(aux, p->infos.tipo) && p->infos.status){
            copia = criar_novo_node_ocr(p->infos);
            if (!temporario) temporario = aux_temporario = copia;
            else 
            {
                aux_temporario->prox = copia;
                aux_temporario = copia;
            }
            encontrou = 1;
        }
    } if(!encontrou){
        printf("Nenhuma ocorrência atendida do tipo %s\n", aux);
        return;
    }

    int opc = menu_amostragem();
    switch_ocr(temporario, opc);

    liberar_temp_ocr(temporario);
    return;
}

void PorInter(node_ocr_t *inicio)
{
    node_ocr_t *p;
    node_ocr_t *temporario = NULL, *aux_temporario = NULL, *copia = NULL;
    u_int teste_ano1, teste_mes1, teste_dia1, teste_ano2, teste_mes2, teste_dia2;
    int inf, sup, data, encontrou = 0;
    int troca;
    u_int verif_data1 =0, verif_data2 =0;

    do{
        verif_data1 =0;
        verif_data2 =0;
        printf("Digite as datas no formato: dd/mm/aaaa, primeiro a menor e depois a maior!\n");
        printf("-->");
        scanf("%d/%d/%d", &teste_dia1, &teste_mes1, &teste_ano1);
        printf("-->");
        scanf("%d/%d/%d", &teste_dia2, &teste_mes2, &teste_ano2);

        verif_data1 = verificacao_data(teste_dia1,teste_mes1,teste_ano1);
        verif_data2 = verificacao_data(teste_dia2,teste_mes2,teste_ano2);

        if(!(verif_data1 && verif_data2)){
            printf("Alguma(s) data está forá do intervalor disponivel. Tente novamente!\n");
        }
    } while (!verif_data1 || !verif_data2);

    /*
    IMPORTANTE, o modelo aaaa/mm/dd é o correto, substituir por dd/mm/aaaa.
    Pode parecer é intuitivo, mas inverte a prioridade de "pesos" da data. 
    */

    inf = teste_ano1 * 10000 + teste_mes1 * 100 + teste_dia1; //aaaa/mm/dd
    sup = teste_ano2 * 10000 + teste_mes2 * 100 + teste_dia2; //aaaa/mm/dd

    if(inf > sup){
        printf("A ordem das datas está invertida, entretanto o erro já foi resolvido!");
        troca = inf;
        inf = sup;
        sup = troca;
    }

    for(p = inicio; p; p = p -> prox){

    data = p->infos.data.ano * 10000 + p->infos.data.mes *100 + p->infos.data.dia; // aaaa/mm/dd 
        if(data <= sup && data >= inf && p->infos.status){
                copia = criar_novo_node_ocr(p->infos);
                if (!temporario) temporario = aux_temporario = copia;
                else 
                {
                    aux_temporario->prox = copia;
                    aux_temporario = copia;
                }
                encontrou = 1;
            } else if(data <= sup && data >= inf && !p->infos.status){
                printf("Ocorrência não atendida\n");
            }     
    } if(!encontrou){
            printf("Não há ocorrências nese intervalo de datas!\n");
            return;
    } 

    int opc = menu_amostragem();
    switch_ocr(temporario, opc);

    liberar_temp_ocr(temporario);
    return;
}