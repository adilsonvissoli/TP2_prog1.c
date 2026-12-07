#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/Gerais.h"
#include "../include/Menus.h"
#include "../include/Tipos.h"
#include "../include/Viatura.h"
#include "../include/Ocorrencia.h"
#include "../include/Atendimento.h"
#include "../include/Arquivos.h"

//ESTRUTURA --> primeiro switch case para 1. 2. ou 3. --> segundo switch case para as funcoes de cada necessidade. (do while para rodar tudo pelo menos uma vez(em cada menu))

int main()
{
    int opcao, opcao1, opcao2, opcao3;
    
    node_via_t *node_via = NULL;
    node_ocr_t *node_ocr = NULL;

    controle_lista_via_t lista_via;
    controle_lista_ocr_t lista_ocr;

    via_t nova_via;
    ocr_t nova_ocr;

    inicializar_lista_viaturas(&lista_via);
    inicializar_lista_ocorrencias(&lista_ocr);

    ler_dados_via(&lista_via);
    ler_dados_ocr(&lista_ocr);

    do {
        opcao = menu();
            switch (opcao) {
                
                case 1:
                do{
                opcao1 = menu_via();
                    switch (opcao1) {
                        case 0:
                        break;
                        case 1: //primeiro o codigo, depois cadastra, depois cria o nó e por fim junta os dois 
                                cadastrarVia(&nova_via, proximoCodigoVia(&lista_via));
                                node_via = criar_novo_node_via(nova_via);
                                if (!node_via) { //node_via == NULL     
                                printf("Falha na criação do nó!\n");
                                } else {
                                    inserir_node_lista_via(&lista_via, node_via);
                                    printf("Viatura cadastrada com sucesso!\n");
                                }
                                break;
                        case 2: listarVia(lista_via.primeiro);
                                break;              
                        case 3: via_ativas(lista_via.primeiro);
                                break;
                        case 4: via_modelo(lista_via.primeiro);
                                break;
                        case 5: via_baixa(lista_via.primeiro);
                                break;
                        case 6: via_verif(lista_via.primeiro);
                                break;
                        case 7: excluir_via(&lista_via, &lista_ocr);
                                break;
                        default: printf("Opção não existente!");
                        break;
                    }
                } while(opcao1 != 0);
                break;
                case 2:
                do{
                opcao2 = menu_ocr();
                    switch (opcao2) {
                        case 0:
                        break;
                        case 1: //primeiro o codigo, depois cadastra, depois cria o nó e por fim junta os dois 
                                cadastrarOcr(&nova_ocr, proximoCodigoOcr(&lista_ocr));
                                node_ocr = criar_novo_node_ocr(nova_ocr);
                                if (!node_ocr) { //node_ocr == NULL     
                                printf("Falha na criação do nó!\n");
                                } else {
                                    inserir_node_lista_ocr(&lista_ocr, node_ocr);
                                    printf("Ocorrência cadastrada com sucesso!\n");
                                }
                                break;
                        case 2: listarOcr(lista_ocr.primeiro);
                                break;
                        case 3: ocr_atendidas(lista_ocr.primeiro);
                                break;
                        case 4: ocr_pendentes(lista_ocr.primeiro);
                                break;
                        case 5: ocr_por_codigo(lista_ocr.primeiro);       
                                break;
                        case 6: ocr_por_tipo(lista_ocr.primeiro);
                                break;
                        case 7: excluir_ocr(&lista_ocr);
                                break;
                        default: printf("Opção não existente!");
                        break;
                    }
                } while (opcao2 != 0);
                break;
                case 3:
                do{
                opcao3 = menu_atendimento();
                    switch (opcao3) {
                        case 0:
                        break;
                        case 1: atendimento(lista_via.primeiro, lista_ocr.primeiro);
                                break;
                        case 2: PorVia(lista_via.primeiro, lista_ocr.primeiro);
                                break;
                        case 3: PorTipo(lista_ocr.primeiro);
                                break;
                        case 4: PorInter(lista_ocr.primeiro);
                                break; 
                        default: printf("Opção não existente!");
                        break;           
                    }
                } while (opcao3 != 0);
                break;
            }
    } while(opcao != 0);
    
    salvar_dados_via(lista_via.primeiro);
    salvar_dados_ocr(lista_ocr.primeiro);

    liberarVia(&lista_via);
    liberarOcr(&lista_ocr);

    return 0;
}