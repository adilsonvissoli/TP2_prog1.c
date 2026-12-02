#ifndef OCORRENCIA_H
#define OCORRENCIA_H

#include "Tipos.h"

//lista encadeada
void inicializar_lista_ocorrencias(controle_lista_ocr_t *ocrs);
ocr_t cadastrarOcr(ocr_t *aux);
node_ocr_t *criar_novo_node_ocr(ocr_t ocr);
void inserir_node_lista_ocr(controle_lista_ocr_t *ctrl, node_ocr_t *node);

//funções da lista
void listarOcr(void);
void atendidas(void);
void pendentes(void);
void por_codigo(void);
void por_tipo(void);

#endif