#ifndef OCORRENCIA_H
#define OCORRENCIA_H

#include "Tipos.h"

//lista encadeada
void inicializar_lista_ocorrencias(controle_lista_ocr_t *ocrs);
void cadastrarOcr(ocr_t *aux, u_int codigo);
node_ocr_t *criar_novo_node_ocr(ocr_t ocr);
void inserir_node_lista_ocr(controle_lista_ocr_t *ctrl, node_ocr_t *node);
void listarOcr(node_ocr_t *inicio);
void liberarOcr(controle_lista_ocr_t *ctrl);
u_int proximoCodigoOcr(controle_lista_ocr_t *ctrl);
node_ocr_t *buscarOcr(node_ocr_t *inicio, int codigo);
void ocr_atendidas(node_ocr_t *inicio);
void ocr_pendentes(node_ocr_t *inicio);
void ocr_por_codigo(node_ocr_t *inicio);
void ocr_por_tipo(node_ocr_t *inicio);
void excluir_ocr(controle_lista_ocr_t *ctrl);
void liberar_temp_ocr(node_ocr_t *inicio);

#endif