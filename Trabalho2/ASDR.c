// Aluno: Pedro Henrique Lanfredi Moreiras - RA: 10441998 - Higienópolis, Mackenzie 

#include "miniLex.h"
#include "tabelaSimbolos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Para utilizar o strcpy


// variaveis globais do analisador sintatico
TAtomo lookahead;
TInfoAtomo info_atomo;
TInfoAtomo next_info_atomo;
int quantidadeVariaveisGlobais = 0;
int quantidadeVariaveisLocais = 0;

int proximoRotulo = 1;
int quantidadeParametros = 0;
int ordemParametroAtual = 0;
TNo *funcaoAtual = NULL;

int novoRotulo() {
    return proximoRotulo++;
}

int calcularNivelAcesso(TNo *identificador) {
    return identificador->nivelMepa;
}

// prototipacao de funcoes
void programa(); 
void bloco();
void declaracao_variaveis();
void declaracao_de_rotinas();
void comando_composto();
void lista_variaveis(Category categoria, int passagemReferencia);
void declaracao_de_funcao();
void declaracao_de_procedimento();
void tipo();
void parametros_formais();
void parametro_formal();
void comando();
void comando_atribuicao();
void comando_entrada(); 
void comando_saida(); 
void comando_condicional();
void comando_repeticao();
void chamada_procedimento();
void lista_expressao();
void expressao();
void operador_relacional();
void expressao_simples();
void operador_adicao();
void termo();
void operador_multiplicacao();
void fator();
void imprime_atomo(TInfoAtomo info);

void consome( TAtomo atomo );

int main(int argc, char *argv[]){

    if (argc != 2) {
        printf("Uso: %s <arquivo>\n", argv[0]);
        return 1;
    }

    iniciarTabelaSimbolos();

    FILE *arquivo = fopen(argv[1], "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo: %s\n", argv[1]);
        liberaTabSimbolos();
        return 1;
    }

    // descobrir tamanho do arquivo 
    fseek(arquivo, 0, SEEK_END);
    long tamanho = ftell(arquivo);
    rewind(arquivo);

    // reservar memória 
    buffer = malloc((tamanho + 1) * sizeof(char));

    if (buffer == NULL) {
    printf("Erro ao alocar memoria\n");
    fclose(arquivo);
    liberaTabSimbolos();
    return 1;
    }

    buffer_inicio = buffer;

    /* ler arquivo */
    size_t lidos = fread(buffer, sizeof(char), tamanho, arquivo);

    /* terminar a string */
    buffer[lidos] = '\0';

    fclose(arquivo);

    // Primeria chamada para inicial o Lookahead
    info_atomo = obter_atomo();
    next_info_atomo = obter_atomo();

    while(info_atomo.atomo == COMENTARIO) {
        // imprime_atomo(info_atomo);

        info_atomo = next_info_atomo;
        next_info_atomo = obter_atomo();
    }
    lookahead = info_atomo.atomo;

    if (lookahead == ERRO) {
    printf("# %d:erro lexico\n", info_atomo.linha);
    free(buffer_inicio);
    liberaTabSimbolos();
    exit(1);
}

    programa();

    if (lookahead == EOS) {
        printf("\n%d linhas analisadas, programa sintaticamente correto\n", contaLinha);
        
        imprimeTabSimbolos();

        liberaTabSimbolos();
        free(buffer_inicio);


    }
    else {
         printf("# %d:erro sintatico, esperado [%s] encontrado [%s]\n",
               info_atomo.linha,
               strAtomo[EOS],
               strAtomo[lookahead]);

        liberaTabSimbolos();
        free(buffer_inicio);
        exit(1);
    }

    return 0;
}

// função para imprimir os atomos no terminal 
void imprime_atomo(TInfoAtomo info) {
    printf("# %d:%s", info.linha, strAtomo[info.atomo]);

    if (info.atomo == IDENTIFICADOR) {
        printf(": %s", info.atributo.id);
    }
    else if (info.atomo == CONSTINT) {
        printf(": %d", info.atributo.numero);
    }
    else if (info.atomo == CONSTCHAR) {
        printf(": %c", info.atributo.ch);
    } 

    printf("\n");
}

void consome( TAtomo atomo){

    if (lookahead == ERRO) {
        printf("# %d:erro lexico\n", info_atomo.linha);
        free(buffer_inicio);
        exit(1);
    }

    if( lookahead == atomo ) {
        // imprime_atomo(info_atomo);
       info_atomo = next_info_atomo;
       next_info_atomo = obter_atomo();

       while(info_atomo.atomo == COMENTARIO) {
        // imprime_atomo(info_atomo);
        info_atomo = next_info_atomo;
        next_info_atomo = obter_atomo();
       }
        lookahead = info_atomo.atomo; 
    }  

    else{
        // tratador de erros sintáticos 
        printf("# %d:erro sintatico, esperado [%s] encontrado [%s]\n",
           info_atomo.linha,
           strAtomo[atomo],
           strAtomo[lookahead]);
           free(buffer_inicio);
    exit(1);
    }
}

// <programa> ::= algoritmo identificador ‘;’ <bloco> ‘.’
void programa(){
    printf("INPP\n");

    consome(ALGORITMO);
    consome(IDENTIFICADOR);
    consome(PONTOE_VIRGULA);
    bloco();
    consome(PONTO);

    if(quantidadeVariaveisGlobais > 0) {
        printf("DMEM %d\n", quantidadeVariaveisGlobais);
    }
    printf("PARA\n");
}

// <bloco> ::= <declaração_variáveis> <declaração_de_rotinas> <comando_composto>
void bloco() {
    
    declaracao_variaveis();
    int L1 = novoRotulo();
    printf("DSVS L%d\n", L1);
    declaracao_de_rotinas();
    printf("L%d:NADA\n", L1);
    comando_composto();
}

// <declaração_variáveis> ::= [ var <lista_variaveis> ‘;’ { <lista_variaveis> ‘;’ } ]

void declaracao_variaveis() {
    if(lookahead == VAR) {
        consome(VAR);
        lista_variaveis(Variavel, 0);
        consome(PONTOE_VIRGULA);

        while(lookahead == IDENTIFICADOR) {
            lista_variaveis(Variavel, 0);
            consome(PONTOE_VIRGULA);
        }
    }

    // reserva espaço para as variáveis globais 
    if (escopoAtual == 0 && quantidadeVariaveisGlobais > 0) {
        printf("AMEM %d\n", quantidadeVariaveisGlobais);
    }

    // reserva espaço para variáveis locais.
    if (escopoAtual != 0 && quantidadeVariaveisLocais > 0) {
        printf("AMEM %d\n", quantidadeVariaveisLocais);
    }
    
}

//<lista_variaveis> ::= identificador { ‘,’ identificador } ‘:’ <tipo>
void lista_variaveis(Category categoria, int passagemReferencia) {
    char identificadores[100][16];
    int quantidade = 0;

    strcpy(identificadores[quantidade], info_atomo.atributo.id);
    quantidade++;

    consome(IDENTIFICADOR);

    while (lookahead == VIRGULA) {
        consome(VIRGULA);

        if (quantidade >= 100) {
            printf("# %d: erro: quantidade excessiva de identificadores\n",
                   info_atomo.linha);

            free(buffer_inicio);
            liberaTabSimbolos();
            exit(1);
        }

        strcpy(identificadores[quantidade], info_atomo.atributo.id);
        quantidade++;

        consome(IDENTIFICADOR);
    }

    consome(DOIS_PONTOS);
    tipo();

    for (int i = 0; i < quantidade; i++) {

        declaraIdentificador(identificadores[i], categoria);

        if (categoria == Parametro) {
            TNo *no = pesquisaIdentificador(
                identificadores[i], escopoAtual
            );

            no->passagemReferencia = passagemReferencia;
        }

        if (categoria == Variavel) {
            if (escopoAtual == 0) {
                quantidadeVariaveisGlobais++;
            } else {
                quantidadeVariaveisLocais++;
            }
        }
    }
}

// <declaracao_de_rotinas> ::= { <declaração_de_função>|<declaração_de_procedimento> }
void declaracao_de_rotinas() {
    while(lookahead == FUNCAO || lookahead == PROCEDIMENTO) {
        if(lookahead == FUNCAO) {
            declaracao_de_funcao();
        }
        else {
            declaracao_de_procedimento();
        }
    }
}

// <declaração_de_função> ::= funcao <tipo> identificador <parametros_formais> <declaracao_de_variaveis> <comando_composto>
void declaracao_de_funcao() {

    char nomeFuncao[16];

    int L1 = novoRotulo();
    int L2 = novoRotulo();

    consome(FUNCAO);
    tipo();

    strcpy(nomeFuncao, info_atomo.atributo.id);
    consome(IDENTIFICADOR);

    // Declara a função no escopo em que foi definida.
    declaraIdentificador(nomeFuncao, Funcao);

    TNo *funcao = pesquisaIdentificador(nomeFuncao, escopoAtual);

    funcao->rotulo = L2;

    // Pula o corpo da função durante a execução principal.
    printf("DSVS L%d\n", L1);

    // Entrada da função.
    printf("L%d:NADA\n", L2);
    printf("ENPR\n");

    entrarEscopo();
    nivelMepa++;

    // variavies responsaveis por salvar os contadores e o contexto da rotina anterior,
    int variaveisLocaisAnteriores = quantidadeVariaveisLocais;
    int parametrosAnteriores = quantidadeParametros;
    TNo *funcaoAnterior = funcaoAtual;

    quantidadeVariaveisLocais = 0;
    quantidadeParametros = 0;

    funcaoAtual = funcao;

    parametros_formais();

    funcao->quantidadeParametros = quantidadeParametros;

    declaracao_variaveis();

    comando_composto();

    // Libera as variáveis locais.
    if (quantidadeVariaveisLocais > 0) {
        printf("DMEM %d\n", quantidadeVariaveisLocais);
    }

    printf("RTPR %d\n", quantidadeParametros);

    funcaoAtual = funcaoAnterior;

    nivelMepa--;
    sairEscopo();

    // restaurando os contadores da rotina anterior
    quantidadeVariaveisLocais = variaveisLocaisAnteriores;
    quantidadeParametros = parametrosAnteriores;

    // Continuação do programa.
    printf("L%d:NADA\n", L1);
}
// <declaracao_de_procedimento> ::= procedimento identificador <parametros_formais> <declaracao_de_variaveis> <comando_composto>
// <declaração_de_procedimento>
void declaracao_de_procedimento() {
    char nomeProcedimento[16];

    consome(PROCEDIMENTO);

    strcpy(nomeProcedimento, info_atomo.atributo.id);
    consome(IDENTIFICADOR);

    declaraIdentificador(nomeProcedimento, Procedimento);

    TNo *procedimento =
        pesquisaIdentificador(nomeProcedimento, escopoAtual);

    int L1 = novoRotulo();
    int L2 = novoRotulo();

    procedimento->rotulo = L2;

    // pula o procedimento
    printf("DSVS L%d\n", L1);

    // entrada do procedimento
    printf("L%d:NADA\n", L2);
    printf("ENPR\n");

    entrarEscopo();
    nivelMepa++;

    // variavies responsaveis por salvar os contadores e o contexto da rotina anterior
    int variaveisLocaisAnteriores = quantidadeVariaveisLocais;
    int parametrosAnteriores = quantidadeParametros;
    TNo *funcaoAnterior = funcaoAtual;

    funcaoAtual = NULL;

    quantidadeVariaveisLocais = 0;
    quantidadeParametros = 0;

    parametros_formais();
    procedimento->quantidadeParametros = quantidadeParametros;
    declaracao_variaveis();
    comando_composto();

    if (quantidadeVariaveisLocais > 0) {
        printf("DMEM %d\n", quantidadeVariaveisLocais);
    }

    printf("RTPR %d\n", quantidadeParametros);

    nivelMepa--;
    sairEscopo();

    // Restaura os contadores da rotina anterior.
    quantidadeVariaveisLocais = variaveisLocaisAnteriores;
    quantidadeParametros = parametrosAnteriores;
    funcaoAtual = funcaoAnterior;

    printf("L%d:NADA\n", L1);
}

// <tipo> ::= caractere | inteiro | logico
void tipo() {

    if(lookahead == CARACTERE) {
        consome(CARACTERE);
    } else if(lookahead == INTEIRO) {
        consome(INTEIRO);
    } else if(lookahead == LOGICO) {
        consome(LOGICO);
    } else {
        printf("# %d:erro sintatico, esperado [tipo] encontrado [%s]\n",
            info_atomo.linha,
            strAtomo[lookahead]);
            free(buffer_inicio);
    exit(1);
    }
}

// <parâmetros_formais> ::= ‘(’ <parâmetro_formal> { ‘;’ parâmetro_formal } ‘)’ |‘(’ ‘)’
void parametros_formais(){
    consome(ABR_PARENTESES);
    if(lookahead != FECH_PARENTESES) {
        parametro_formal();
        while (lookahead == PONTOE_VIRGULA)
        {
            consome(PONTOE_VIRGULA);
            parametro_formal();
        }
    }
    consome(FECH_PARENTESES);
}

// <parâmetro_formal> ::= [var] <lista_variaveis>
void parametro_formal() {
    int porReferencia = 0;

    if (lookahead == VAR) {
        porReferencia = 1;
        consome(VAR);
    }

    int quantidadeAntes = proximoEnderecoParametro;

    lista_variaveis(Parametro, porReferencia);

    int quantidadeDeclarada =
        quantidadeAntes - proximoEnderecoParametro;

    quantidadeParametros += quantidadeDeclarada;
}

// <comando_composto> ::= inicio <comando> { ‘;’ <comando> } fim
void comando_composto() {
    consome(INICIO);
    comando();
    while (lookahead == PONTOE_VIRGULA)
    {
        consome(PONTOE_VIRGULA);
        comando();
    }
    consome(FIM);
}

/* <comando> ::= <comando_atribuição> |
<comando_entrada> |
<comando_saida> |
<comando_condicional> |
<comando_repeticao> |
<chamada_procedimento> |
<comando_composto> */
void comando() {

    if(lookahead == INICIO) {
        comando_composto();
    }
    else if(lookahead == LEIA) {
        comando_entrada();
    } else if(lookahead == ESCREVA){
        comando_saida();
    } else if(lookahead == SE) {
        comando_condicional();
    } else if(lookahead == ENQUANTO) {
        comando_repeticao();
    } else if(lookahead == IDENTIFICADOR) {
        if(next_info_atomo.atomo == ATRIBUICAO) {
            comando_atribuicao();
        } else {
            chamada_procedimento();
        }
    } else {
        printf("Erro sintatico: esperado [comando] encontrado [%s]\n",
           strAtomo[lookahead]);
           free(buffer_inicio);
    exit(1);
    }
}

// <comando_atribuição> ::= identificador ‘:=’ <expressão>
void comando_atribuicao() {

    char id[16];

    strcpy(id, info_atomo.atributo.id);

    TNo *identificador = pesquisaIdentificador(id, escopoAtual);

    if (identificador == NULL) {

        printf("# %d: erro semantico: identificador '%s' nao declarado\n",
               info_atomo.linha, id);

        free(buffer_inicio);
        liberaTabSimbolos();
        exit(1);
    }

    // Verifica se o identificador pode receber atribuicao.
    if (identificador->categoria != Variavel &&
        identificador->categoria != Parametro &&
        !(identificador->categoria == Funcao &&
          funcaoAtual != NULL &&
          strcmp(identificador->ID, funcaoAtual->ID) == 0)) {

        printf("# %d: erro semantico: identificador '%s' nao pode receber atribuicao\n",
               info_atomo.linha, id);

        free(buffer_inicio);
        liberaTabSimbolos();
        exit(1);
    }

    consome(IDENTIFICADOR);
    consome(ATRIBUICAO);

    expressao();

    // Atribuicao ao resultado da propria funcao.
    if (identificador->categoria == Funcao) {

        printf("ARMZ %d,%d\n",
        calcularNivelAcesso(identificador),
        identificador->endereco);

    }
    // Parametro passado por referencia.
    else if (identificador->categoria == Parametro &&
             identificador->passagemReferencia == 1) {

        printf("ARMI %d,%d\n",
               calcularNivelAcesso(identificador),
               identificador->endereco);

    }
    // Variavel ou parametro passado por valor.
    else {

        printf("ARMZ %d,%d\n",
        calcularNivelAcesso(identificador),
        identificador->endereco);
    }
}



// <comando_entrada> ::= leia ‘(’ identificador { ‘,’ identificador } ‘)’
void comando_entrada() {
    char id[16];
    TNo *identificador;

    consome(LEIA);
    consome(ABR_PARENTESES);

    // verifica o primeiro identificador
    strcpy(id, info_atomo.atributo.id);

    identificador = pesquisaIdentificador(id, escopoAtual);

    if (identificador == NULL) {
        printf("# %d: erro semantico: identificador '%s' nao declarado\n",
               info_atomo.linha, id);

        free(buffer_inicio);
        liberaTabSimbolos();
        exit(1);
    }

    if (identificador->categoria != Variavel &&
        identificador->categoria != Parametro) {
        printf("# %d: erro semantico: identificador '%s' nao pode ser utilizado em leia()\n",
               info_atomo.linha, id);

        free(buffer_inicio);
        liberaTabSimbolos();
        exit(1);
    }

    printf("LEIT\n");
    if (identificador->categoria == Parametro &&
    identificador->passagemReferencia == 1) {

        printf("ARMI %d,%d\n",
        calcularNivelAcesso(identificador),
        identificador->endereco);

    } else {

        printf("ARMZ %d,%d\n",
        calcularNivelAcesso(identificador),
        identificador->endereco);
    }

    consome(IDENTIFICADOR);

    // verifica os demais identificadores
    while (lookahead == VIRGULA) {
        consome(VIRGULA);

        strcpy(id, info_atomo.atributo.id);

        identificador = pesquisaIdentificador(id, escopoAtual);

        if (identificador == NULL) {
            printf("# %d: erro semantico: identificador '%s' nao declarado\n",
                   info_atomo.linha, id);

            free(buffer_inicio);
            liberaTabSimbolos();
            exit(1);
        }

        if (identificador->categoria != Variavel &&
            identificador->categoria != Parametro) {
            printf("# %d: erro semantico: identificador '%s' nao pode ser utilizado em leia()\n",
                   info_atomo.linha, id);

            free(buffer_inicio);
            liberaTabSimbolos();
            exit(1);
        }
        
        printf("LEIT\n");
        if (identificador->categoria == Parametro &&
            identificador->passagemReferencia == 1) {

            printf("ARMI %d,%d\n",
            calcularNivelAcesso(identificador),
            identificador->endereco);

        } else {

            printf("ARMZ %d,%d\n",
            calcularNivelAcesso(identificador),
            identificador->endereco);
        }

        consome(IDENTIFICADOR);
    }

    consome(FECH_PARENTESES);
}

// <comando_saida> ::= escreva ‘(’ <lista_expressão> ‘)’
void comando_saida() {
    consome(ESCREVA);
    consome(ABR_PARENTESES);
    lista_expressao();
    consome(FECH_PARENTESES);
}

// <comando_condicional> ::= se <expressão> entao <comando> [ senao <comando> ]
void comando_condicional() {
    int L1 = novoRotulo();
    int L2 = novoRotulo();

    consome(SE);
    expressao();
    consome(ENTAO);
    printf("DSVF L%d\n", L1);
    comando();
    if(lookahead == SENAO) {
        printf("DSVS L%d\n", L2);
        printf("L%d:NADA\n", L1);
        consome(SENAO);

        comando();
        printf("L%d:NADA\n", L2);
    }
    else {
        printf("L%d:NADA\n", L1);
    }
}

// <comando_repeticao> ::= enquanto <expressão> faca <comando>
void comando_repeticao() {
    int L1 = novoRotulo();
    int L2 = novoRotulo();

    printf("L%d:NADA\n", L1);
    consome(ENQUANTO);
    expressao();

    printf("DSVF L%d\n", L2);
    consome(FACA);
    comando();
    printf("DSVS L%d\n", L1);
    printf("L%d:NADA\n", L2);
}

// <chamada_procedimento> ::= identificador [ ‘(’ <lista_expressão> ‘)’ ]

void chamada_procedimento() {

    char id[16];
    int quantidadeArgumentos = 0;

    strcpy(id, info_atomo.atributo.id);

    TNo *identificador =
        pesquisaIdentificador(id, escopoAtual);

    if (identificador == NULL ||
        identificador->categoria != Procedimento) {

        printf("# %d: erro semantico: identificador '%s' nao e um procedimento declarado\n",
               info_atomo.linha, id);

        free(buffer_inicio);
        liberaTabSimbolos();
        exit(1);
    }

    consome(IDENTIFICADOR);

    if (lookahead == ABR_PARENTESES) {

        consome(ABR_PARENTESES);

        if (lookahead != FECH_PARENTESES) {

            expressao();
            quantidadeArgumentos++;

            while (lookahead == VIRGULA) {
                consome(VIRGULA);
                expressao();
                quantidadeArgumentos++;
            }
        }

        consome(FECH_PARENTESES);
    }

    if (quantidadeArgumentos !=
        identificador->quantidadeParametros) {

        printf("# %d: erro semantico: quantidade incorreta de argumentos em '%s'\n",
               info_atomo.linha, id);

        free(buffer_inicio);
        liberaTabSimbolos();
        exit(1);
    }

    printf("CHPR L%d\n", identificador->rotulo);
}


// <lista_expressão> ::= <expressão> { ‘,’ <expressão> }
void lista_expressao() {
    expressao();
    printf("IMPR\n");
    while(lookahead == VIRGULA) {
        consome(VIRGULA);
        expressao();
        printf("IMPR\n");
    }
}

// <expressão> ::= <expressão_simples> [ <operador_relacional> <expressão_simples> ]
void expressao() {
    expressao_simples();

    if (lookahead == DIFERENTE ||
        lookahead == MENOR ||
        lookahead == MENOR_IGUAL ||
        lookahead == MAIOR_IGUAL ||
        lookahead == MAIOR ||
        lookahead == IGUAL) {

        TAtomo operador = lookahead;

        operador_relacional();
        expressao_simples();

        // A comparação deve acontecer depois dos dois operandos.
        switch (operador) {
            case DIFERENTE: printf("CMDG\n"); break;
            case MENOR: printf("CMME\n"); break;
            case MENOR_IGUAL: printf("CMEG\n"); break;
            case MAIOR_IGUAL: printf("CMAG\n"); break;
            case MAIOR: printf("CMMA\n"); break;
            case IGUAL: printf("CMIG\n"); break;
            default: break;
        }
    }
}
// <operador_relacional> ::= ‘<>’ | ‘<’ | ‘<=’ | ‘>=’ | ‘>’ | ‘=’
void operador_relacional() {

    if(lookahead == DIFERENTE) {
        consome(DIFERENTE);
         
    } else if(lookahead == MENOR) {
        consome(MENOR);
      
    } else if(lookahead == MENOR_IGUAL) {
        consome(MENOR_IGUAL);
      
    } else if(lookahead == MAIOR_IGUAL) {
        consome(MAIOR_IGUAL);
      
    } else if(lookahead == MAIOR) {
        consome(MAIOR);
     
    } else if(lookahead == IGUAL) {
        consome(IGUAL);
       
    }
}

// <expressão_simples> ::= <termo> { <operador_adição> <termo> }
void expressao_simples() {
    termo();

    while (lookahead == SOMA || lookahead == SUBTR ||
           lookahead == MOD || lookahead == OU) {

        TAtomo operador = lookahead;

        operador_adicao();
        termo();

        switch(operador) {
            case SOMA: printf("SOMA\n"); break;
            case SUBTR: printf("SUBT\n"); break;
            case MOD: printf("MODI\n"); break;
            case OU: printf("DISJ\n"); break;
            default: break;
        }
    }
}

// <operador_adição> ::= ‘+’ | ‘-’ | mod | ou
void operador_adicao() {

    if(lookahead == SOMA) {
        consome(SOMA);
    } else if(lookahead == SUBTR) {
        consome(SUBTR);
    } else if(lookahead == MOD) {
        consome(MOD);
    } else if (lookahead == OU) {
        consome(OU);
    }
}

// <termo> ::= <fator> { <operador_multiplicação> <fator> }
void termo() {
    fator();

    while (lookahead == MULT || lookahead == DIV ||
           lookahead == E) {

        TAtomo operador = lookahead;

        operador_multiplicacao();
        fator();

        switch(operador) {
            case MULT: printf("MULT\n"); break;
            case DIV: printf("DIVI\n"); break;
            case E: printf("CONJ\n"); break;
            default: break;
        }
    }
}

// <operador_multiplicação> ::= ‘*’ | div | e
void operador_multiplicacao() {

    if(lookahead == MULT) {
        consome(MULT);
    } else if(lookahead == DIV) {
        consome(DIV);
    } else if(lookahead == E) {
        consome(E);
    }
}

// <fator> ::= identificador [ ‘(’ <lista_expressão> ‘)’ ] | constint | constchar |‘(’ <expressão> ‘)’ | ( ‘+’ | ‘-’ | nao ) <fator> | verdadeiro | falso


void fator() {

    if (lookahead == IDENTIFICADOR) {

        char id[16];
        strcpy(id, info_atomo.atributo.id);

        TNo *identificador = pesquisaIdentificador(id, escopoAtual);

        if (identificador == NULL) {
            printf("# %d: erro semantico: identificador '%s' nao declarado\n",
                   info_atomo.linha, id);

            free(buffer_inicio);
            liberaTabSimbolos();
            exit(1);
        }

        consome(IDENTIFICADOR);

        // Chamada de funcao.
if (lookahead == ABR_PARENTESES) {

    // Verifica se o identificador pertence à categoria função.
    if (identificador->categoria != Funcao) {

        printf("# %d: erro semantico: identificador '%s' nao e uma funcao\n",
               info_atomo.linha, id);

        free(buffer_inicio);
        liberaTabSimbolos();
        exit(1);
    }

    // Inicializa a quantidade de argumentos enviados à função.
    int quantidadeArgumentos = 0;

    // Consome o parêntese de abertura.
    consome(ABR_PARENTESES);

    // Verifica se existem argumentos na chamada.
    if (lookahead != FECH_PARENTESES) {

        // Analisa a primeira expressão enviada à função.
        expressao();

        quantidadeArgumentos++;

        // Analisa os demais argumentos separados por vírgula.
        while (lookahead == VIRGULA) {

            consome(VIRGULA);

            expressao();

            quantidadeArgumentos++;
        }
    }

    // Consome o parêntese de fechamento.
    consome(FECH_PARENTESES);

    // Verifica se a quantidade de argumentos corresponde a quantidade de parametro na função
    if (quantidadeArgumentos != identificador->quantidadeParametros) {

        printf("# %d: erro semantico: quantidade incorreta de argumentos em '%s'\n",
               info_atomo.linha, id);

        free(buffer_inicio);
        liberaTabSimbolos();
        exit(1);
    }

    // Gera a chamada da função na máquina MEPA.
    printf("CHPR L%d\n", identificador->rotulo);
}

        // Chamada de funcao sem parenteses.
        else if (identificador->categoria == Funcao) {

        // Verifica se a função possui parâmetros declarados.
        if (identificador->quantidadeParametros != 0) {

            printf("# %d: erro semantico: funcao '%s' exige argumentos\n",
            info_atomo.linha, id);

            free(buffer_inicio);
            liberaTabSimbolos();
            exit(1);
        }

        // Gera a chamada da função sem argumentos.
        printf("CHPR L%d\n", identificador->rotulo);
    }

        // Variaveis e parametros.
        else if (identificador->categoria == Variavel ||
            identificador->categoria == Parametro) {

        if (identificador->categoria == Parametro &&
            identificador->passagemReferencia == 1) {

            printf("CRVI %d,%d\n",
                    calcularNivelAcesso(identificador),
                    identificador->endereco);

        } else {

            printf("CRVL %d,%d\n",
            calcularNivelAcesso(identificador),
            identificador->endereco);
            }
        }

        else {

            printf("# %d: erro semantico: identificador '%s' nao pode ser utilizado como variavel\n",
                   info_atomo.linha, id);

            free(buffer_inicio);
            liberaTabSimbolos();
            exit(1);
        }
    }

    else if (lookahead == CONSTINT) {

        printf("CRCT %d\n", info_atomo.atributo.numero);
        consome(CONSTINT);

    }

    // reconhece uma constante do tipo caractere.
    else if (lookahead == CONSTCHAR) {

        printf("CRCT %d\n", (unsigned char)info_atomo.atributo.ch);
        consome(CONSTCHAR);
    }

    else if (lookahead == ABR_PARENTESES) {

        consome(ABR_PARENTESES);
        expressao();
        consome(FECH_PARENTESES);

    }

    else if (lookahead == SOMA ||
             lookahead == SUBTR ||
            lookahead == NAO) {
        
        TAtomo operador = lookahead;

        consome(lookahead);
        fator();

        // aplicando a subtração do sinal do valor na pilha.
        if (operador == SUBTR) {
            printf("INVR\n");
        }

        // aplicando a negação lógica do valor na pilha.
        else if (operador == NAO) {
            printf("NEGA\n");
        }
    }

    else if (lookahead == VERDADEIRO) {

        // representa verdadeiro pelo valor 1 na máquina MEPA
        printf("CRCT 1\n");
        consome(VERDADEIRO);

    }

    else if (lookahead == FALSO) {
        
        // representa falso pelo valor 0 na máquina MEPA
        printf("CRCT 0\n");
        consome(FALSO);

    }

    else {

        printf("# %d: erro sintatico, esperado [fator] encontrado [%s]\n",
               info_atomo.linha,
               strAtomo[lookahead]);

        free(buffer_inicio);
        liberaTabSimbolos();
        exit(1);
    }
}
