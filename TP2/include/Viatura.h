#ifndef VIATURA_H
#define VIATURA_H

#include "Tipos.h"

//lista encadeada
void inicializar_lista_viaturas(controle_lista_via_t *vias);
void cadastrarVia(via_t *aux, u_int codigo);
node_via_t *criar_novo_node_via(via_t via);
void inserir_node_lista_via(controle_lista_via_t *ctrl, node_via_t *node);
void listarVia(node_via_t *inicio);
void liberarVia(controle_lista_via_t *ctrl);
u_int proximoCodigoVia(controle_lista_via_t *ctrl);
node_via_t *buscarVia(node_via_t *inicio, u_int codigo);
int via_ativas(node_via_t *inicio);
void via_modelo(node_via_t *inicio);
void via_baixa(node_via_t *inicio);
void via_verif(node_via_t *inicio);
void excluir_via(controle_lista_via_t *ctrl_via, controle_lista_ocr_t *ctrl_ocr);
void liberar_temp_via(node_via_t *inicio);

#endif