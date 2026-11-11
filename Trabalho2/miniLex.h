// Aluno: Pedro Henrique Lanfredi Moreiras - RA: 10441998 - Higienópolis, Mackenzie 
#include <stdio.h>
#include <ctype.h> //isascii
#include <string.h>
#include <stdlib.h> // atof

// definindo o TAmoto 
typedef enum{
    ERRO,
    IDENTIFICADOR,
    CONSTINT,
    CONSTCHAR,
    ALGORITMO, 
    CARACTERE,
    DIV,
    E,
    ENQUANTO,
    ENTAO,
    ESCREVA,
    FACA,
    FALSO,
    FIM,
    FUNCAO,
    INICIO,
    INTEIRO,
    LEIA,
    LOGICO,
    MOD,
    OU,
    PROCEDIMENTO,
    SE,
    SENAO,
    VAR,
    VERDADEIRO,
    PONTOE_VIRGULA,
    VIRGULA, 
    DOIS_PONTOS,
    ABR_PARENTESES,
    FECH_PARENTESES, 
    SOMA, 
    SUBTR,
    MULT,
    ATRIBUICAO,
    DIFERENTE,
    MENOR, 
    MENOR_IGUAL,
    MAIOR, 
    MAIOR_IGUAL,
    IGUAL,
    COMENTARIO,
    PONTO,
    NAO, 
    EOS
}TAtomo;

extern char *strAtomo[];
extern int contaLinha;
extern char *buffer;
extern char *buffer_inicio;

// estrutura para comunicar com o analisador sintatico
typedef struct{
    TAtomo atomo;
    int linha;
    union {
        int numero; // atributo do átomo *constint* (constante inteira)
        char id[16]; // atributo *identificador*
        char ch; // atributo do átomo *constchar* (constante caractere)
    } atributo;
}TInfoAtomo;

// declaração das funções 
void reconhece_id(TInfoAtomo *info_atomo);
void reconhece_constint(TInfoAtomo *info_atomo);
void reconhece_constchar(TInfoAtomo *info_atomo);
TInfoAtomo  obter_atomo(void);