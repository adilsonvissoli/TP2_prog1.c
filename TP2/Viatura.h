#ifndef VIATURA_H
#define VIATURA_H

#include "Tipos.h"

struct viatura cadastrarVia(void);
int inserirVia (node_via_t **lista, via_t via);
void listarVia(void);
void ativas(void);
void modelo(void);
void baixa(void);
void verif(void);

#endif