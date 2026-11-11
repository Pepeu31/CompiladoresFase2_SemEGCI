// Aluno: Pedro Henrique Lanfredi Moreiras - RA: 10441998 - Higienópolis, Mackenzie 
/*
Para compilar no vscode use:
gcc -Wall -Wno-unused-result -g -Og miniLex.c ASDR.c -o compilador

-Wall: habilita todos avisos do compilador. Este modo indica possíveis erros cometidos no programa.
-Og: somente aplicar otimizações que não atrapalham debuging.
-g: informações para debug usando gdb
-o: output -- nome do executável gerado 
*/

// utilizando os elementos declarados do arquivo "miniLex.h"
#include "miniLex.h"

char *strAtomo[] = { "Erro lexico",
    "identificador",
    "constint",
    "constchar",
    "algoritmo",
    "caractere",
    "div",
    "e",
    "enquanto",
    "entao",
    "escreva",
    "faca",
    "falso",
    "fim",
    "funcao",
    "inicio",
    "inteiro",
    "leia",
    "logico",
    "mod",
    "ou",
    "procedimento",
    "se",
    "senao",
    "var",
    "verdadeiro",
    "ponto_virgula", 
    "virgula", 
    "dois_pontos",
    "abre_par",
    "fecha_par",
    "mais",
    "menos",
    "multiplicacao",
    "atribuicao",
    "diferente",
    "menor",
    "menor_igual",
    "maior",
    "maior_igual",
    "igual",
    "comentario",
    "ponto",
    "nao",
    "Fim de buffer" };

// variaveis globais
char *buffer = NULL; 
char *buffer_inicio = NULL;
char lexema[20];
int contaLinha = 1;

TInfoAtomo  obter_atomo(void){
    TInfoAtomo info_atomo;
    info_atomo.atomo = ERRO;
    // elimina espacos, faz a contagem de linhas 
    while(*buffer == ' ' || *buffer == '\n' || *buffer == '\t' || *buffer == '\r'){
        if(*buffer == '\n')
            contaLinha++; // variavel do lexico
        buffer++; 
    }
    // linha onde o token da linha começa
    int linha_token = contaLinha;

    if(*buffer == 0) // final de buffer
            info_atomo.atomo = EOS;
        else if( isdigit(*buffer)) // reconhece numero
            reconhece_constint(&info_atomo);

        else if(isalpha(*buffer)) {// reconhece id
            reconhece_id(&info_atomo);

            char palavra[16];

            // copia o valor presente em info_atomo.atributo.id para o vetor de char palavra
            strcpy(palavra, info_atomo.atributo.id);

            // estrutura de repetição for, com o intuito de transformas os caracteres em minúsculo (tolower)
            for(int i = 0; palavra[i] != '\0'; i++) {
                palavra[i] = tolower(palavra[i]);
            }

            // compara o valor da palavra com a palavra reservada 
            if (strcmp(palavra, "algoritmo") == 0)
             info_atomo.atomo = ALGORITMO;

            else if (strcmp(palavra, "caractere") == 0)
            info_atomo.atomo = CARACTERE;

            else if (strcmp(palavra, "div") == 0)
             info_atomo.atomo = DIV;

            else if (strcmp(palavra, "e") == 0)
             info_atomo.atomo = E;

            else if (strcmp(palavra, "enquanto") == 0)
             info_atomo.atomo = ENQUANTO;

            else if (strcmp(palavra, "entao") == 0)
             info_atomo.atomo = ENTAO;

            else if (strcmp(palavra, "escreva") == 0)
             info_atomo.atomo = ESCREVA;

            else if (strcmp(palavra, "faca") == 0)
             info_atomo.atomo = FACA;

            else if (strcmp(palavra, "falso") == 0)
             info_atomo.atomo = FALSO;

            else if (strcmp(palavra, "fim") == 0)
             info_atomo.atomo = FIM;

            else if (strcmp(palavra, "funcao") == 0)
             info_atomo.atomo = FUNCAO;

            else if (strcmp(palavra, "identificador") == 0)
             info_atomo.atomo = IDENTIFICADOR;

            else if (strcmp(palavra, "inicio") == 0)
             info_atomo.atomo = INICIO;

            else if (strcmp(palavra, "inteiro") == 0)
             info_atomo.atomo = INTEIRO;

            else if (strcmp(palavra, "leia") == 0)
             info_atomo.atomo = LEIA;

            else if (strcmp(palavra, "logico") == 0)
             info_atomo.atomo = LOGICO;

            else if (strcmp(palavra, "mod") == 0)
             info_atomo.atomo = MOD;

            else if (strcmp(palavra, "ou") == 0)
             info_atomo.atomo = OU;

            else if (strcmp(palavra, "procedimento") == 0)
             info_atomo.atomo = PROCEDIMENTO;

            else if (strcmp(palavra, "se") == 0)
             info_atomo.atomo = SE;

            else if (strcmp(palavra, "senao") == 0)
             info_atomo.atomo = SENAO;

            else if (strcmp(palavra, "var") == 0)
             info_atomo.atomo = VAR;

            else if (strcmp(palavra, "verdadeiro") == 0)
             info_atomo.atomo = VERDADEIRO;

            else if (strcmp(palavra, "nao") == 0)
             info_atomo.atomo = NAO;
        
        }

        else if(*buffer == '\'') {
            reconhece_constchar(&info_atomo);
        }

        else if(*buffer == ';'){
            info_atomo.atomo = PONTOE_VIRGULA;
            buffer++;
        }

        else if(*buffer == ','){
            info_atomo.atomo = VIRGULA;
            buffer++;
        }

        else if(*buffer == ':'){
            buffer++;
            if(*buffer == '=') {
                info_atomo.atomo = ATRIBUICAO;
                buffer++;
            }

            else {
                info_atomo.atomo = DOIS_PONTOS;
            } 
        }

        else if(*buffer == '('){
            info_atomo.atomo = ABR_PARENTESES;
            buffer++;
        }

        else if(*buffer == ')'){
            info_atomo.atomo = FECH_PARENTESES;
            buffer++;
        }

        else if(*buffer == '+'){
            info_atomo.atomo = SOMA;
            buffer++;
        }

        else if(*buffer == '-'){
            info_atomo.atomo = SUBTR;
            buffer++;
        }

        else if(*buffer == '*'){
            info_atomo.atomo = MULT;
            buffer++;
        }

        else if(*buffer == '<'){
            buffer++;
            if(*buffer == '>') {
                info_atomo.atomo = DIFERENTE;
                buffer++;
            }

            else if(*buffer == '=') {
                info_atomo.atomo = MENOR_IGUAL;
                buffer++;
            }

            else {
                info_atomo.atomo = MENOR;
            }
        }

        else if(*buffer == '>'){
            buffer++;
            if(*buffer == '=') {
                info_atomo.atomo = MAIOR_IGUAL;
                buffer++;
            }
            else {
                info_atomo.atomo = MAIOR;
            }
        }

        else if(*buffer == '='){
            info_atomo.atomo = IGUAL;
            buffer++;
        }

        else if(*buffer == '{') {
            buffer++;
            if(*buffer == '-') {

                while(1) {
                    // declara como erro, caso não encontre nenhum elemento após o inicio do comentário ({-})
                    if(*buffer == '\0') {
                        info_atomo.atomo = ERRO;
                        break;
                    }
                    // pula uma linha, caso encontre o \n
                    if(*buffer == '\n') {
                        contaLinha++;
                        buffer++;
                    }
                    // verifica se o comentário chegou ao final e pula 2 no buffer (-})
                    else if(*buffer == '-' && *(buffer + 1) == '}') {
                        buffer = buffer + 2;
                        info_atomo.atomo = COMENTARIO;
                        break;
                    }
                    else {
                        // pula os elmentos dentro do comentário
                        buffer++;
                    }
                }
            }
            else {
                info_atomo.atomo = ERRO;
            }
        }

        else if(*buffer == '.'){
            info_atomo.atomo = PONTO;
            buffer++;
        }
        
         info_atomo.linha = linha_token;
        return info_atomo;
}



// letra → a|b|...|z|A|B|...|Z|
// digito → 0|1|...|9
// identifier → letra(letra| _ |digito)*
void reconhece_id (TInfoAtomo *info_atomo) {
    int tam = 0;
    info_atomo->atomo = ERRO;
    
    if( isalpha(*buffer)) {
        info_atomo->atributo.id[tam] = *buffer;
        tam++;
        buffer++;
        goto q1;
    } 
    
    return;

    q1: 
        if( isalpha(*buffer) || isdigit(*buffer) || *buffer == '_' ) {
            if (tam < 15) {
                info_atomo->atributo.id[tam] = *buffer;
            }
            tam++;
            buffer++;
            goto q1;
        } 

        if(tam > 15) {
            return;
        }
        info_atomo->atributo.id[tam] = '\0';
        info_atomo->atomo = IDENTIFICADOR;
        return;



}

// constint → digito+((E(+|ε)digito+)|ε)
void reconhece_constint(TInfoAtomo *info_atomo) {
     int expo = 0;
    info_atomo->atomo = ERRO;


    if(isdigit(*buffer)) {
    info_atomo->atributo.numero = *buffer  - '0';
    buffer++;
    goto q1;

    }

q1:
    if(isdigit(*buffer)) {
        info_atomo->atributo.numero =
            info_atomo->atributo.numero * 10 + (*buffer - '0');

        buffer++;
        goto q1;
    }

    else if (*buffer == 'E' || *buffer == 'e') {
    buffer++;
    goto q2;
    }
    info_atomo->atomo = CONSTINT;
    return;

q2: 
    // Implementar q2 = (+|ε), q3 = digito+ e q4 = digito ou aceita.

    if (*buffer == '+') {
        buffer++;
        goto q3;
    }

    if (isdigit(*buffer)) {
        expo = *buffer - '0';
        buffer++;
        goto q4;
    }

    return;

q3: 
    if(isdigit(*buffer)) {
        expo = *buffer - '0';
        buffer++;
        goto q4;
    }
    return;

q4: 
    if(isdigit(*buffer)) {
        expo = expo * 10 + (*buffer - '0');
        buffer++;
        goto q4;
    }

    goto q5;

q5:
    if (expo > 0) {
        info_atomo->atributo.numero *= 10;
        expo--;
        goto q5;
    }

        info_atomo->atomo = CONSTINT;
        return;
}

void reconhece_constchar(TInfoAtomo *info_atomo) {
    info_atomo->atomo = ERRO;

    if(*buffer == '\'') {
        buffer++;
        goto q1;
    }
    return;

q1: 
    if(isascii(*buffer)) {
        info_atomo->atributo.ch = *buffer;
        buffer++;
        goto q2;
    }
    return;

q2:
    if(*buffer == '\'') {
        buffer++;
        goto q3;
    }
    return;

q3: 
    info_atomo->atomo = CONSTCHAR;
    return;

}
