#ifndef ATENDIMENTO_H
#define ATENDIMENTO_H

#include "Tipos.h"

void atendimento(node_via_t *vias, node_ocr_t *ocrs);
void PorVia(node_via_t *vias, node_ocr_t *inicio);
void PorTipo(node_ocr_t *inicio);
void PorInter(node_ocr_t *inicio);

#endif