#include <stdio.h>
#include <string.h>
#include "../include/Gerais.h"
#include "../include/Arquivos.h"

void imprimirVia(via_t *v)
{
    //verif_via();

    printf("\n\nCódigo..............: %02i", v->codigo);
    printf("\nTipo................: %s", v->tipo);
    printf("\nFabricante..........: %s", v->fabricante);
    printf("\nModelo..............: %s", v->modelo);
    printf("\nAno de produção.....: %i", v->producao);
    printf("\nvalor...............: %.2f", v->valor);
    printf("\nSituação............: %s", v->situacao ? "Ativa" : "Parada");
}

void imprimirOcr(ocr_t *o)
{
    //verif_ocr();

    printf("\n\nCódigo...............: %02i", o->codigo);
    printf("\nTipo.................: %s",  o->tipo);
    printf("\nData.................: %02i/%02i/%i", o->data.dia, o->data.mes, o->data.ano);
    printf("\nRegistrante..........: %s",  o->nome);
    printf("\nStatus de ocorrência.: %s",  o->status ? "Atendida" : "Pendente");
    printf("\nViatura responsável..: %i",  o->codigo_via);
}

void switch_via(node_via_t *inicio, int opc)
{
    node_via_t *p;

    switch (opc){
        case 0: break;

        case 1: for (p = inicio; p; p = p->prox) imprimirVia(&p->infos);
            break;

        case 2: exportar_csv_viaturas(inicio);
            break;

        case 3: exportar_html_viaturas(inicio);
            break;

        default: printf("Opção invalida\n");
            break;
    }
}

void switch_ocr(node_ocr_t *inicio, int opc)
{
    node_ocr_t *p;

    switch (opc){
        case 0: break;

        case 1: for (p = inicio; p; p = p->prox) imprimirOcr(&p->infos);
            break;

        case 2: exportar_csv_ocorrencias(inicio);
            break;

        case 3: exportar_html_ocorrencias(inicio);
            break;

        default: printf("Opção invalida\n");
            break;
    }
}

void minusculo(string minuscula)
{
    for (int i=0;minuscula[i] != '\0'; i++){
        if(minuscula[i] >= 65 && minuscula[i] <=90){
            minuscula[i] += 32;
        }
    }
}

int verificacao_data(u_int dia, u_int mes, u_int ano)
{
    const u_int meses_31[] = {1, 3, 5, 7, 8, 10, 12};
    const u_int meses_30[] = {4, 6, 9, 11};

    if(ano > 1800 && ano <= 2026){
        for(int i=0; i<7; i++){
            //meses com 31 dias
            if(mes == meses_31[i]){
                if(dia >= 1 && dia <= 31){
                    return 1;
                }
            }
            //meses com 30 dias
            else if(mes == meses_30[i]){
                if(dia >= 1 && dia <= 30){
                    return 1;
                }
            }
            //mes 2
            else if(mes == 2) {
                //bissexto
                if(ano % 4 == 0 && dia >= 1 && dia <=29){
                    return 1;
                }
                //nao bissexto
                if(ano % 4 != 0 && dia >= 1 && dia <= 28){
                    return 1;
                }
            }
        } 
    }
    return 0;
}