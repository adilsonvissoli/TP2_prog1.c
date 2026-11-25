#ifndef OCORRENCIA_H
#define OCORRENCIA_H

#include "Tipos.h"

void inicializar_lista_ocorrencias(controle_lista_ocr_t *ocrs);
struct ocorrencia cadastrarOcr(void);
int inserir_via(node_ocr_t **lista, ocr_t ocr);
void listarOcr(void);
void atendidas(void);
void pendentes(void);
void por_codigo(void);
void por_tipo(void);

#endif