COMPILADOR FASE 1 — ANALISADORES LÉXICO E SINTÁTICO

Aluno: Pedro Henrique Lanfredi Moreiras
RA: 10441998

Link do projeto no Github: https://github.com/Pepeu31/CompiladoresFase1_LexESin

1. Descrição

Implementação da primeira fase de um compilador para a linguagem Portugol,
envolvendo análise léxica e análise sintática.


2. Arquivos

- miniLex.h  — definições dos átomos e da estrutura TInfoAtomo.
- miniLex.c  — contendo a implementação do analisador léxico.
- ASDR.c     — contendo a implementação do analisador sintático.
- teste.txt  - entrada com o primeiro exemplo do enunciado proposto
- teste2.txt - entrada com o segundo exemplo do enunciado proposto


3. Como Compilar e Executar o projeto? 

Para a compilação e execução do código, devido a decisão de organizar o código em diferentes arquivos, a maneira para se executar o arquivo é através da execução dos dois comando a seguir:

"gcc -Wall -Wno-unused-result -g -Og miniLex.c ASDR.c -o compilador"

"./compilador nome_do_arquivo_de_Teste.txt"

Exemplo: ./compilador teste.txt


4. Funcionalidades Implementadas:

Análise léxica:
- Reconhecimento de identificadores.
- Reconhecimento das palavras reservadas.
- Reconhecimento do constint (constantes inteiras).
- Reconhecimento de constchar (constantes inteiras).
- Reconhecimento dos operadores e delimitadores da linguagem.
- Reconhecimento de comentários no formato {- ... -}.
- Contagem das linhas do arquivo, inclusive dentro de comentários.
- Detecção de erros léxicos.
- Armazenamento do lexema do identificador em atributo.id.
- Armazenamento do valor da constante inteira em atributo.numero.
- Armazenamento do caractere em atributo.ch.

Análise sintática:
- Implementação da função consome().
- Implementação da gramática Portugol por análise descendente
  recursiva.
- Utilização de lookahead para decidir as produções da gramática.
- Tratamento de comentários recebidos do analisador léxico.
- Detecção e apresentação de erros sintáticos.
- Apresentação do átomo esperado e do átomo encontrado.


5. Decisões de Design na Implementação:

Cada um dos analisadores foi separado em códigos diferentes. O motivo dessa decisão, foi relacionada a melhor organização do código, além do melhor entendimento e funcionamento de cada um dos analisadores, para a melhor compreensão de suas devidas implementações, além de cada um ter sido desenvolvido em etapas diferente: Primeiro o Léxico, Separação do Léxico e Sintático (Assim como mostrado nas diferentes aulas presenciais e online).

O analisador léxico utiliza um buffer contendo todo o conteúdo do
arquivo-fonte. A variável buffer percorre os caracteres à medida que
os átomos são reconhecidos.

Foi também utilizada uma segunda informação de átomo (next_info_atomo) no
analisador sintático, com o objetivo de garantir decisões que dependem do próximo
átomo, como diferenciar uma atribuição de uma chamada de procedimento.

Os comentários são reconhecidos pelo analisador léxico e repassados
ao analisador sintático, assim como solicitado pelo enunciado. 
Além disso, o analisador sintático descarta os comentários antes de continuar a análise.

Os identificadores são armazenados em atributo.id preservando o
lexema original, inclusive sua combinação de letras maiúsculas e
minúsculas. A comparação com palavras reservadas é feita sem
diferenciar maiúsculas de minúsculas.


6. Testes Realizados:

O compilador foi testado em dois sistemas operacionais diferentes, sendo eles: Em um MacBook Pro com chip M4, onde foi realizado o desenvolvimento do projeto; E no sistema Windows, com o objetivo de testar se o comportamento do compilador se mantinha consistente, mesmo em outro sistema operacional. 

Foram realizados testes voltados para testar: Erros sintáticos, erros léxicos, comandos condicionais, comandos de entrada e saída, identificadores de letra maiúscula e minúscula, comentários de múltiplas linhas e expressões aritméticas. 

Porém, para a entrega do projeto, foi optado por apenas deixar os exemplos mostrados no enunciado que, foram também testados, e condizem com a saída esperada 

7. Validação de Memória:

A validação de memória foi realizada utilizando o seguinte comando solicitado:

valgrind --leak-check=yes ./compilador teste.txt

Assim como citado anteriormente, o comando foi testado em 2 Sistemas operacionais diferentes (MacBook Pro com chip M4 e no sistema operacional Windows). A partir dos resultados, nenhum dos dois sistemas apontou erros relacionados a vazamento de memória. 

8. Status do Projeto:

A análise léxica e a análise sintática previstas para esta fase foram
implementadas e testadas com diferentes programas de entrada.

No estado atual, o compilador reconhece os elementos léxicos
especificados e realiza a análise sintática de acordo com a gramática
fornecida pelo enunciado.


9. Bugs ou Limitações:

Até o momento, durante a execução e teste nos dois diferentes sistemas operacionais, não foram identificados bugs conhecidos que impeçam
a execução dos testes realizados.