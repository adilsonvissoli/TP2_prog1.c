#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "Tipos.h"

int salvar_dados_via(node_via_t *inicio);
int salvar_dados_ocr(node_ocr_t *inicio);

int ler_dados_via(controle_lista_via_t *ctrl);
int ler_dados_ocr(controle_lista_ocr_t *ctrl);

int exportar_csv_viaturas(node_via_t *inicio);
int exportar_csv_ocorrencias(node_ocr_t *inicio);

int exportar_html_viaturas(node_via_t *inicio);
int exportar_html_ocorrencias(node_ocr_t *inicio);

#endif