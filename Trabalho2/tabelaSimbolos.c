// Aluno: Pedro Henrique Lanfredi Moreiras - RA: 10441998 - Higienópolis, Mackenzie 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabelaSimbolos.h"
#include "miniLex.h"


TTabelaSimbolos tabelaSimbolos;
extern TInfoAtomo info_atomo;


// Definindo as variáveis globais
int escopoAtual = 0;
int proximoEscopo = 1;

int proximoEnderecoGlobal = 0;
int proximoEnderecoLocal = 0;
int proximoEnderecoParametro = -3;
int nivelMepa = 0;

// Controle dos escopos
#define MAX_ESCOPOS 100

int escoposAnteriores[MAX_ESCOPOS];
int enderecosLocaisAnteriores[MAX_ESCOPOS];
int enderecosParametrosAnteriores[MAX_ESCOPOS];

int topoEscopo = 0;


// Função que inicializa a tabela de símbolos
void iniciarTabelaSimbolos() {
   for (int i = 0; i < PRIME_NUMER; i++) {
        tabelaSimbolos.entradas[i] = NULL;
    }

    escopoAtual = 0;
    proximoEscopo = 1;

    proximoEnderecoGlobal = 0;
    proximoEnderecoLocal = 0;
    proximoEnderecoParametro = -3;

    nivelMepa = 0;
    topoEscopo = 0;
}

// Função que pesquisa identificadores globais e locais no código 
TNo *pesquisaIdentificador(char *id, int escopoAtual) {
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

// Função que insere os valores na tabela de símbolos/hash
void insereIdentificador(char *id, Category categoria, int escopo, int endereco, int nivelMepa) {
     // verifica se o tamanho do vetor é de 16 caracteres.
    if (strlen(id) > 15) {
        printf("Erro: identificador excede o limite permitido.\n");
        exit(1);
    }

    // calculando o hash
    int hash = hashMack(id);
    TNo *atual = tabelaSimbolos.entradas[hash];

    while (atual != NULL) {
        if (strcmp(atual->ID, id) == 0 && atual->escopo == escopo) {
            printf("\n#%d: erro semantico: identificador '%s' ja declarado\n",info_atomo.linha, id);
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
    novo->nivelMepa = nivelMepa;
    novo->rotulo = -1;
    novo->passagemReferencia = 0;
    novo->quantidadeParametros = 0;
    novo->ordemParametro = -1;

    // inserindo no início da lista encadeada
    novo->prox = tabelaSimbolos.entradas[hash];

    tabelaSimbolos.entradas[hash] = novo;
}

// Função que imprime as informações dos elementos presentes na tabela de símbolos
void imprimeTabSimbolos() {
   printf("\nTABELA DE SIMBOLOS\n");

    for(int i = 0; i < PRIME_NUMER; i++) {
        TNo *atual = tabelaSimbolos.entradas[i];

        while(atual != NULL) {
            printf("Entrada: [%d] | ID: %s | ", i, atual->ID);

            switch (atual->categoria) {

                case Variavel:
                    printf("Categoria: Variavel | ");
                    printf("Endereco: %d | ", atual->endereco);
                    break;

                case Parametro:
                    printf("Categoria: Parametro | ");
                    printf("Endereco: %d | ", atual->endereco);
                    break;

                case Funcao:
                    printf("Categoria: Funcao | ");
                    break;

                case Procedimento:
                    printf("Categoria: Procedimento | ");
                    break;
            }

             printf(
                "Escopo: %d | Nivel MEPA: %d\n",
                atual->escopo,
                atual->nivelMepa
            );

            atual = atual->prox;
        }
    }
}

// Função para a liberação de memória da tabela de símbolos
void liberaTabSimbolos() {
for(int i = 0; i < PRIME_NUMER; i++) {
        TNo *atual = tabelaSimbolos.entradas[i];

        while(atual != NULL) {
            TNo *temp = atual;
            atual = atual->prox;
            free(temp);
        }

        tabelaSimbolos.entradas[i] = NULL;
    }
}

// Função que obtém o próximo endereço de memória disponível baseado no escopo (local ou global)
int obterProximoEndereco(Category categoria) {

    if (categoria == Parametro) {
        return proximoEnderecoParametro--;
    }

    if (escopoAtual == 0) {
        return proximoEnderecoGlobal++;
    }

    return proximoEnderecoLocal++;
}

// Função responsável para entrar em um próximo escopo (local ou global)
void entrarEscopo() {
    if (topoEscopo >= MAX_ESCOPOS) {
        printf("Erro: limite de escopos excedido.\n");
        exit(1);
    }

    escoposAnteriores[topoEscopo] = escopoAtual;

    enderecosLocaisAnteriores[topoEscopo] =
        proximoEnderecoLocal;

    enderecosParametrosAnteriores[topoEscopo] =
        proximoEnderecoParametro;

    topoEscopo++;

    escopoAtual = proximoEscopo++;

    proximoEnderecoLocal = 0;
    proximoEnderecoParametro = -3;
}

// Função responsável para sair do escopo atual e retornar ao anterior (local ou global)
void sairEscopo() {
    if (topoEscopo <= 0) {
        return;
    }

    topoEscopo--;

    escopoAtual = escoposAnteriores[topoEscopo];

    proximoEnderecoLocal =
    enderecosLocaisAnteriores[topoEscopo];

    proximoEnderecoParametro =
    enderecosParametrosAnteriores[topoEscopo];
}

// Função que declara um identificador na tabela de símbolos
void declaraIdentificador(char *id, Category categoria) {

    int endereco = -1;

    if (categoria == Variavel ||
        categoria == Parametro) {

        endereco = obterProximoEndereco(categoria);
    }

    insereIdentificador(
        id,
        categoria,
        escopoAtual,
        endereco,
        nivelMepa
    );
}