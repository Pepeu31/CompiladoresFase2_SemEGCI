// Aluno: Pedro Henrique Lanfredi Moreiras - RA: 10441998 - Higienópolis, Mackenzie 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabelaSimbolos.h"
#include "miniLex.h"


TTabelaSimbolos tabelaSimbolos;
extern TInfoAtomo info_atomo;

// Função que inicializa a tabela de símbolos
void iniciarTabelaSimbolos() {
    for(int i = 0; i < PRIME_NUMER; i++) {
        tabelaSimbolos.entradas[i] = NULL;
    }
}

// Função que pesquisa identificadores globais e locais no código 
void pesquisaIdentificador(char *id, int escopoAtual) {
    int hash = hashMack(id);

    // obtendo o início da lista
    TNo *atual = tabelaSimbolos.entradas[hash];

    while (atual != NULL) {

         // verifica se o identificador e escopo
        if (strcmp(atual->ID, id) == 0 &&
            atual->escopo == escopoAtual) {

            return atual;
        }

        atual = atual->prox;
    }
    // se não encontrou localmente, pesquisa no escopo global
    if (escopoAtual != 0) {

        atual = tabelaSimbolos.entradas[hash];

        while (atual != NULL) {

            if (strcmp(atual->ID, id) == 0 &&
                atual->escopo == 0) {

                return atual;
            }

            atual = atual->prox;
        }
    }
    // identificador não encontrado
    return NULL;
}

void insereIdentificador(char *id, Category categoria, int escopo, int endereco) {
    int hash = hashMack(id);
    TNo *atual = tabelaSimbolos.entradas[hash];

    while (atual != NULL) {
        if (strcmp(atual->ID, id) == 0) {
            printf("\n#%2d:erro semantico, identifcador '%s' ja declarada\n", info_atomo.linha, id);
            exit(1);
        }
        atual = atual->prox;
    }

    // alocando memória para o novo identificador
    TNo *novo = (TNo *) malloc(sizeof(TNo));

    if (novo == NULL) {
        printf("Erro ao alocar memoria para identificador.\n");
        exit(1);
    }

    // preenche os campos do novo nó
    strcpy(novo->ID, id);
    novo->categoria = categoria;
    novo->escopo = escopo;
    novo->endereco = endereco;

    // inserindo no início da lista encadeada
    novo->prox = tabelaSimbolos.entradas[hash];

    tabelaSimbolos.entradas[hash] = novo;
}
