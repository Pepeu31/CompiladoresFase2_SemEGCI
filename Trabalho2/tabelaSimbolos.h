// Aluno: Pedro Henrique Lanfredi Moreiras - RA: 10441998 - Higienópolis, Mackenzie 

#include <stdio.h>
#include <stdlib.h>

#define PRIME_NUMER 211 // numero primo para reduzir colisoes

typedef enum Categoria {
    Variavel,
    Parametro,
    Funcao,
    Procedimento
}Category;

typedef struct _TNo{
    char ID[16];
    int endereco;
    Category categoria;
    int escopo;
    // aqui você deve declarar os outros campos que julgar necessário para
    // armazenar os identificadores
    struct _TNo *prox;
}TNo;

typedef struct {
    TNo *entradas[PRIME_NUMER];
}TTabelaSimbolos;

// declaração das funções 
void iniciarTabelaSimbolos(void);
TNo *pesquisaIdentificador(char *id, int escopoAtual);
void insereIdentificador(char *id, Category categoria, int escopo, int endereco);
void imprimeTabSimbolos(void);
void liberaTabSimbolos(void);

void entrarEscopo(void);
void sairEscopo(void);
void declaraIdentificador(
    char *id,
    Category categoria
);

int obterProximoEndereco(Category categoria);
int hashMack(char *s);
int escopoAtual = 0;
int proximoEscopo = 1;

int proximoEnderecoGlobal = 0;
int proximoEnderecoLocal = 0;
