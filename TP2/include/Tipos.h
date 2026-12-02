#ifndef TIPOS_H
#define TIPOS_H

#define T 100

//tipo inteiro estritamente positivo
typedef unsigned int u_int;

//criação do tipo string
typedef char string[T];


typedef struct viatura {
    u_int codigo; // xx
    string tipo; //carro ou moto
    string fabricante; //marca
    string modelo; // modelo
    int producao; // ano de produção
    float valor; //valor de aquisição
    int situacao; //1 ativa, 0 parada
} via_t;
//toda nova ocorrencia entra como pendente

typedef struct data {
    int dia;
    int mes;
    int ano;
} data_t;

//tipos de dados de uma ocorrência
typedef struct ocorrencia {
    int codigo;
    string tipo; //assalto, latrocínio, roubo, furto, acidente de trânsito, estupro, estorção.
    struct data data; //struct de 3 ints
    string nome;
    int status; //1 atendida, 0 pendente
    int codigo_via;
} ocr_t;

typedef struct node_via {
    via_t infos;
    struct node_via *prox;
} node_via_t;

typedef struct node_ocr {
    ocr_t infos;
    struct node_ocr *prox;
} node_ocr_t;   

typedef struct controle_lista_via {
    node_via_t *primeiro;
    node_via_t *ultimo;
    int qtd_via;
} controle_lista_via_t;

typedef struct controle_lista_ocr {
    node_ocr_t *primeiro;
    node_ocr_t *ultimo;
    int qtd_ocr;
} controle_lista_ocr_t;


#endif