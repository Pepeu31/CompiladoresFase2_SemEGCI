// Aluno: Pedro Henrique Lanfredi Moreiras - RA: 10441998 - Higienópolis, Mackenzie 

#include <stdio.h>
#include <stdlib.h>

#define PRIME_NUMER 211 // numero primo para reduzir colisoes

typedef struct _TNo{
    char ID[16];
    int endereço;
    // aqui você deve declarar os outros campos que julgar necessário para
    // armazenar os identificadores
    struct _TNo *prox;
}TNo;

typedef struct {
    TNo *entradas[PRIME_NUMER];
}TTabelaSimbolos;