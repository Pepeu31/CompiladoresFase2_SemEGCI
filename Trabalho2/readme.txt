COMPILADOR FASE 2 — ANALISE SEMANTICA E GERAÇÃO DE CÓDIGO

Aluno: Pedro Henrique Lanfredi Moreiras
RA: 10441998

Link do projeto no Github: https://github.com/Pepeu31/CompiladoresFase2_SemEGCI.git

1. Descrição

Implementação da segunda fase de um compilador para a linguagem Portugol,
envolvendo análise semântica(declaração e corpo do programa) e Geração de código intermediário.

O projeto foi desenvolvido com base na implementação da primeira fase, mantendo as funcionalidades de análise léxica e sintática e acrescentando a verificação semântica dos identificadores, o gerenciamento da Tabela de Símbolos e a geração das instruções MEPA.


2. Arquivos

- miniLex.h  — definições dos átomos e da estrutura TInfoAtomo.
- miniLex.c  — contendo a implementação do analisador léxico.
- ASDR.c     — contendo a implementação do analisador sintático.
- tabelaSimbolos.h — definições das estruturas TNo, TTabelaSimbolos e das categorias dos 			     identificadores.
- tabelaSimbolos.c — implementação da Tabela de Símbolos, gerenciamento de escopos e operações 			     de inserção e pesquisa de identificadores.
- hash_mack.o — arquivo objeto disponibilizado para realizar o cálculo da função Hash utilizada 		na Tabela de Símbolos. (Fornecido pelo professor)
- teste.txt  - entrada com o primeiro exemplo do enunciado proposto do trabalho 1
- teste2.txt, teste3.txt, teste4.txt, teste5.txt, teste6.txt, teste7.txt - arquivos de entrada utilizados para testar o compilador.


3. Como Compilar e Executar o projeto? 

Para a compilação e execução do código, devido a decisão de organizar o código em diferentes arquivos, a maneira para se executar o arquivo é através da execução dos dois comando a seguir:

"gcc -Wall -Wno-unused-result -g -Og ASDR.c miniLex.c tabelaSimbolos.c hash_mack.o -o compilador"

"./compilador nome_do_arquivo_de_Teste.txt"

Exemplo: ./compilador teste.txt


4. Funcionalidades Implementadas:

Análise Semantica: 
- Implementação de uma Tabela de Símbolos utilizando uma estrutura HashTable com 211 entradas.
- Utilização de listas encadeadas para armazenar os identificadores e tratar colisões na tabela.
- Armazenamento das categorias dos identificadores: variáveis, parâmetros, funções e procedimentos.
- Controle de escopos globais e locais.
- Armazenamento dos endereços das variáveis e parâmetros.
- Armazenamento do nível de acesso MEPA dos identificadores.
- Verificação de declarações duplicadas dentro do mesmo escopo.
- Verificação de identificadores não declarados durante a utilização no corpo do programa.
- Verificação da categoria dos identificadores de acordo com sua utilização, evitando operações incompatíveis.
- Verificação da quantidade de argumentos informados em chamadas de funções e procedimentos.
- Identificação e apresentação de erros semânticos com indicação da linha correspondente.

Geração de Código Intermediário (MEPA)
- Geração das instruções MEPA diretamente nas funções do analisador sintático.
- Geração de instruções para operações aritméticas e relacionais.
- Geração de instruções para atribuição de valores.
- Geração de instruções para comandos de entrada (leia) e saída (escreva).
- Geração de instruções para estruturas condicionais (se/senao).
- Geração de instruções para estruturas de repetição (enquanto).
- Geração de rótulos para controle de fluxo do programa.
- Geração de instruções para chamadas e retornos de funções e procedimentos.
- Tratamento de parâmetros passados por valor e por referência.
- Utilização dos níveis de acesso para referenciar variáveis globais e locais.
- Impressão das instruções MEPA geradas quando não são identificados erros.
- Impressão da Tabela de Símbolos ao final da análise.
- Apresentação da entrada da tabela Hash correspondente a cada identificador.
- Apresentação do identificador e de sua categoria.
- Apresentação dos endereços para variáveis e parâmetros.
- Apresentação dos escopos e níveis de acesso MEPA.


5. Decisões de Design na Implementação:

Assim como na fase anterior, cada um dos analisadores foi separado em códigos diferentes. O motivo dessa decisão, foi relacionado à melhor organização do código, além do melhor entendimento e funcionamento de cada um dos analisadores, para a melhor compreensão de suas devidas implementações. Principalmente, durante essa etapa, foi iniciada a implementação da tabela de símbolos (separados pelos arquivos tabelaSimbolos.c e tabelasSimbolos.h), o analisador semântico e, por fim, os devidos prints e alterações para a devida geração de código (presentes no arquivos ASDR.c). 

Em algumas funções das expressões, foram realizados prints em locais diferentes, como os prints de operadores como SOMA, SUBT... dentro de expressao_simples, isso foi realizado com o objetivo de manter a ordem correta desses elementos na MEPA na hora da geração de código. 

Também foi implementado o controle de escopos, diferenciando os identificadores globais daqueles declarados dentro de funções e procedimentos. Foram armazenadas informações adicionais, como categoria, endereço, nível MEPA, rótulos e quantidade de parâmetros, necessárias para a análise semântica e geração de código.

6. Testes Realizados:

Devido a limitações do sistema operacional, o compilador foi testado em da apenas um sistema operacional, onde, durante o desenvolvimento, foi utilizado um MacBook Pro com chip M4, para o desenvolvimento do projeto; E no sistema Windows, para realizar os devidos testes no MEPA fornecido pelo professor, além dos arquivos "testa_hash_mack.c" e os demais testes de execução com o arquivo "hash_mack.o". 

A validação dos códigos MEPA gerados no compilador foram todos testados no repositório fornecido pelo professor no enunciado. 

7. Validação de Memória:

A validação de memória foi realizada utilizando o seguinte comando solicitado:

valgrind --leak-check=yes ./compilador teste.txt

Assim como citado anteriormente, o comando foi testado apenas no sistema operacional Windows com wls). A partir dos resultados, não foi apontado nenhum erro relacionado a vazamento de memória. 

8. Status do Projeto:

A segunda fase do compilador foi implementada, contemplando a análise semântica e a geração de código intermediário MEPA, mantendo as funcionalidades de análise léxica e sintática desenvolvidas na fase anterior.

O compilador possui implementação da Tabela de Símbolos utilizando HashTable, controle de escopos, verificação de identificadores e suas categorias, além da geração de instruções MEPA para as construções reconhecidas pela gramática.

Os códigos gerados foram gerados baseados na máquina virtual MEPA disponibilizada pelo professor no enunciado.


9. Bugs ou Limitações:

Até o momento, durante a execução e teste no wsl no Windows, não foram identificados bugs conhecidos que impeçam a execução dos testes realizados, tanto pelo compilador, quanto na MEPA.
