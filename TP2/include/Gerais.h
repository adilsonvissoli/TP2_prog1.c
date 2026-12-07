#ifndef GERAIS_H
#define GERAIS_H

#include "Tipos.h"

void imprimirVia(via_t *v);
void imprimirOcr(ocr_t *o);
void switch_via(node_via_t *inicio, int opc);
void switch_ocr(node_ocr_t *inicio, int opc);
void minusculo(string palavra);
int verificacao_data(u_int dia, u_int mes, u_int ano);

#endif