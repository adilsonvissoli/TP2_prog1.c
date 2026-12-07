#ifndef GERAIS_H
#define GERAIS_H

#include "Tipos.h"

void imprimirVia(via_t *v);
void imprimirOcr(ocr_t *o);
void switch_via(via_t *p);
void switch_ocr(ocr_t *p);
//void verif_via();
//void verif_ocr();
void minusculo(string palavra);
int verificacao_data(u_int dia, u_int mes, u_int ano);

#endif