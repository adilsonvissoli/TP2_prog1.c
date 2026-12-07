#include <stdio.h>
#include "../include/Tipos.h"
#include "../include/Arquivos.h"

#include <stdio.h>
#include "../include/Tipos.h"
#include "../include/Arquivos.h"
#include "../include/Viatura.h"
#include "../include/Ocorrencia.h"

#define ARQ_VIA "viaturas.bin"
#define ARQ_OCR "ocorrencias.bin"

int salvar_dados_via(node_via_t *inicio)
{
    FILE *fp = fopen(ARQ_VIA, "wb");
    node_via_t *p;

    if (!fp) {
        printf("Erro ao salvar as viaturas!\n");
        return 0;
    }

    for (p = inicio; p; p = p->prox) {
        fwrite(&p->infos, sizeof(via_t), 1, fp);
    }

    fclose(fp);
    return 1;
}

int salvar_dados_ocr(node_ocr_t *inicio)
{
    FILE *fp = fopen(ARQ_OCR, "wb");
    node_ocr_t *p;

    if (fp == NULL) {
        printf("Erro ao salvar as ocorrências!\n");
        return 0;
    }

    for (p = inicio; p != NULL; p = p->prox) {
        fwrite(&p->infos, sizeof(ocr_t), 1, fp);
    }

    fclose(fp);
    return 1;
}

int ler_dados_via(controle_lista_via_t *ctrl)
{
    FILE *fp = fopen(ARQ_VIA, "rb");
    via_t via;
    node_via_t *node;

    if (!fp) {
        return 1;
    }

    while (fread(&via, sizeof(via_t), 1, fp)) {
        node = criar_novo_node_via(via);
        if (!node) {
            printf("Sem memória ao carregar as viaturas");
            fclose(fp);
            return 0;
        }
        inserir_node_lista_via(ctrl, node);
    }

    fclose(fp);
    return 1;
}

int ler_dados_ocr(controle_lista_ocr_t *ctrl)
{
    FILE *fp = fopen(ARQ_OCR, "rb");
    ocr_t ocr;
    node_ocr_t *node;

    if (!fp) {
        return 1;
    }

    while (fread(&ocr, sizeof(ocr_t), 1, fp)) {
        node = criar_novo_node_ocr(ocr);
        if (!node) {
            printf("Sem memória ao carregar as ocorrências");
            fclose(fp);
            return 0;
        }
        inserir_node_lista_ocr(ctrl, node);
    }

    fclose(fp);
    return 1;
}

int exportar_csv_viaturas(node_via_t *inicio)
{
    FILE *fp;
    node_via_t *p;

    fp = fopen("viaturas.csv", "w");

    if (!fp) {
        printf("Erro ao produzir o arquivo csv\n");
        return 0;
    }

    fprintf(fp, "Codigo;Tipo;Fabricante;Modelo;Ano;Valor;Situacao\n");

    for (p = inicio; p; p = p->prox) {
        fprintf(fp, "%u;%s;%s;%s;%d;%.2f;%s\n",
            p->infos.codigo,
            p->infos.tipo,
            p->infos.fabricante,
            p->infos.modelo,
            p->infos.producao,
            p->infos.valor,
            p->infos.situacao == 1 ? "Ativa" : "Parada");
    }

    fclose(fp);

    printf("Arquivo csv pronto\n");

    return 1;
}


int exportar_csv_ocorrencias(node_ocr_t *inicio)
{
    FILE *fp;
    node_ocr_t *p;

    fp = fopen("ocorrencias.csv", "w");

    if (!fp) {
        printf("Erro ao produzir o arquivo csv\n");
        return 0;
    }

    fprintf(fp, "Codigo;Tipo;Dia;Mes;Ano;Nome;Status;Codigo_Viatura\n");

    for (p = inicio; p; p = p->prox) {
        fprintf(fp, "%d;%s;%d;%d;%d;%s;%s;%d\n",
            p->infos.codigo,
            p->infos.tipo,
            p->infos.data.dia,
            p->infos.data.mes,
            p->infos.data.ano,
            p->infos.nome,
            p->infos.status == 1 ? "Atendida" : "Pendente",
            p->infos.codigo_via);
    }

    fclose(fp);

    printf("Arquivo csv pronto\n");

    return 1;
}

int exportar_html_viaturas(node_via_t *inicio)
{
    FILE *fp = fopen("viaturas.html", "w");
    node_via_t *p;

    if (!fp) {
        printf("Erro ao produzir o arquivo HTML!\n");
        return 0;
    }

    fprintf(fp,
        "<!DOCTYPE html>\n<html lang=\"pt-br\">\n<head>\n"
        "<meta charset=\"UTF-8\">\n<title>Viaturas</title>\n"
        "</head>\n<body>\n"
        "<h1>Viaturas cadastradas</h1>\n"
        "<table>\n<thead><tr>"
        "<th>Código</th><th>Tipo</th><th>Fabricante</th><th>Modelo</th>"
        "<th>Ano</th><th>Valor</th><th>Situação</th>"
        "</tr></thead>\n<tbody>\n");

    for (p = inicio; p; p = p->prox) {
        fprintf(fp,
            "<tr><td>%u</td><td>%s</td><td>%s</td><td>%s</td>"
            "<td>%d</td><td>%.2f</td><td>%s</td></tr>\n",
            p->infos.codigo,
            p->infos.tipo,
            p->infos.fabricante,
            p->infos.modelo,
            p->infos.producao,
            p->infos.valor,
            p->infos.situacao ? "Ativa" : "Parada");
    }

    fprintf(fp, "</tbody>\n</table>\n</body>\n</html>\n");
    fclose(fp);
    printf("Arquivo HTML pronto: viaturas.html\n");
    return 1;
}

int exportar_html_ocorrencias(node_ocr_t *inicio)
{
    FILE *fp = fopen("ocorrencias.html", "w");
    node_ocr_t *p;

    if (!fp) {
        printf("Erro ao produzir o arquivo HTML!\n");
        return 0;
    }

    fprintf(fp,
        "<!DOCTYPE html>\n<html lang=\"pt-br\">\n<head>\n"
        "<meta charset=\"UTF-8\">\n<title>Ocorrências</title>\n"
        "</head>\n<body>\n"
        "<h1>Ocorrências registradas</h1>\n"
        "<table>\n<thead><tr>"
        "<th>Código</th><th>Tipo</th><th>Data</th><th>Registrante</th>"
        "<th>Status</th><th>Viatura</th>"
        "</tr></thead>\n<tbody>\n");

    for (p = inicio; p; p = p->prox) {
        fprintf(fp,
            "<tr><td>%d</td><td>%s</td><td>%02d/%02d/%d</td><td>%s</td>"
            "<td>%s</td><td>%d</td></tr>\n",
            p->infos.codigo,
            p->infos.tipo,
            p->infos.data.dia,
            p->infos.data.mes,
            p->infos.data.ano,
            p->infos.nome,
            p->infos.status ? "Atendida" : "Pendente",
            p->infos.codigo_via);
    }

    fprintf(fp, "</tbody>\n</table>\n</body>\n</html>\n");
    fclose(fp);
    printf("Arquivo HTML pronto: ocorrencias.html\n");
    return 1;
}