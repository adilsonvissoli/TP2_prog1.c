#ifndef VIATURA_H
#define VIATURA_H

#include "Tipos.h"

//lista encadeada
void inicializar_lista_viaturas(controle_lista_via_t *vias);
via_t cadastrarVia(via_t *aux);
node_via_t *criar_novo_node_via(via_t via);
void inserir_node_lista_via(controle_lista_via_t *ctrl, node_via_t *node);

//funções da lista
void listarVia(node_via_t *inicio);
void ativas(void);
void modelo(void);
void baixa(void);
void verif(void);

#endif