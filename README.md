# Análise Técnica do Sistema de Gestão Dinâmica de Clientes em Linguagem C

## 1. Problemas de Segurança Existentes

O sistema desenvolvido apresenta um bom nível de segurança para um projeto acadêmico, principalmente por utilizar funções mais seguras como `fgets()` para leitura de strings e por realizar validações básicas de entrada de dados. Entretanto, ainda existem alguns pontos que podem representar riscos em aplicações reais.

Um dos principais pontos é a utilização da função `system("cls")` e `system("clear")` para limpeza da tela. Essas funções executam comandos diretamente no sistema operacional, o que pode gerar problemas de segurança, além de reduzir a portabilidade do programa entre diferentes sistemas.

Outro ponto importante é a validação simplificada do e-mail. O sistema verifica apenas se existe o caractere `@`, permitindo entradas inválidas como:

* @
* abc@
* @gmail
* @@@@

Além disso, o programa ainda depende do correto funcionamento do buffer de entrada do teclado, podendo apresentar comportamentos inesperados caso o usuário digite dados muito grandes ou formatos incorretos.

---

# 2. Riscos de Erro por Entrada do Usuário

O programa trata corretamente vários erros comuns de entrada, especialmente na leitura da idade utilizando:

```c
if (scanf("%d", &idade) != 1)
```

Isso evita falhas quando o usuário digita letras no lugar de números.

Entretanto, ainda existem alguns riscos relacionados à entrada de dados:

* O usuário pode cadastrar nomes vazios.
* O e-mail pode possuir formato inválido.
* Entradas extremamente longas podem deixar caracteres residuais no buffer do teclado.
* A busca exige o nome exato, dificultando pesquisas parciais.

Mesmo sem causar falhas graves, essas situações podem comprometer a qualidade dos dados armazenados.

---

# 3. Risco de Vazamento de Memória ou Estouro de Buffer

O sistema foi desenvolvido utilizando boas práticas de manipulação de memória.

O risco de estouro de buffer foi minimizado com o uso da função `fgets()`, que limita a quantidade de caracteres lidos:

```c
fgets(nome, 50, stdin);
```

Dessa forma, o programa evita problemas clássicos causados por funções inseguras como `gets()`.

Em relação ao gerenciamento de memória, o sistema utiliza corretamente as funções:

* malloc
* realloc
* free

A memória alocada dinamicamente é liberada ao final da execução utilizando:

```c
free(clientes);
```

Isso evita vazamentos de memória em condições normais de funcionamento.

---

# 4. Melhorias na Organização do Código

O código apresenta uma boa organização inicial, utilizando funções separadas para cada responsabilidade do sistema. Entretanto, algumas melhorias poderiam deixá-lo mais profissional.

Uma melhoria importante seria separar o projeto em múltiplos arquivos:

* main.c
* cliente.c
* cliente.h

Também seria interessante utilizar constantes com `#define` para evitar números fixos espalhados pelo código:

```c
#define TAM_NOME 50
#define TAM_EMAIL 50
```

Outra melhoria seria criar funções específicas de validação, como:

```c
int validarEmail(char email[]);
```

Isso tornaria o código mais modular e reutilizável.

---

# 5. Possíveis Bugs Ocultos

Apesar do sistema funcionar corretamente na maior parte dos testes, alguns problemas ocultos ainda podem ocorrer.

O principal deles está relacionado ao buffer do teclado. A mistura de `scanf()`, `getchar()` e `fgets()` pode gerar comportamentos inesperados dependendo da entrada do usuário.

Outro possível problema é a aceitação de nomes vazios ou e-mails inválidos, o que compromete a integridade dos dados cadastrados.

Também existe a limitação da busca por nome, que exige correspondência exata utilizando:

```c
strcasecmp()
```

Isso impede buscas parciais e pode dificultar o uso do sistema.

---

# 6. Arquitetura de Código e Boas Práticas

O projeto apresenta diversas boas práticas importantes da linguagem C.

Entre os principais pontos positivos estão:

* Uso de struct para organização dos dados.
* Separação em funções.
* Uso de alocação dinâmica de memória.
* Tratamento de erros.
* Uso correto de ponteiros.
* Liberação da memória ao final do programa.

A utilização de uma variável temporária no `realloc()` demonstra um entendimento correto do gerenciamento de memória dinâmica, algo considerado uma prática profissional importante.

O sistema também possui boa legibilidade visual no terminal, utilizando títulos, separadores e tabelas organizadas.

---

# 7. Tentativas de Quebrar o Programa

Durante os testes, algumas entradas foram utilizadas para verificar a robustez do sistema.

## Teste 1 — Nome vazio

O sistema aceita nomes vazios apenas pressionando ENTER.

Problema:

* cadastro inconsistente.

## Teste 2 — E-mail inválido

Entradas como:

```txt
@
```

são aceitas pelo sistema.

Problema:

* validação insuficiente.

## Teste 3 — Texto muito grande

O programa não sofre estouro de buffer devido ao uso do `fgets()`, porém caracteres excedentes permanecem no buffer do teclado.

## Teste 4 — Falha de memória

Foi analisado o comportamento caso o `realloc()` falhe por falta de memória.

O sistema se comporta corretamente, mantendo os dados antigos preservados.

---

# 8. Lógica de Negócio e Brechas de Validação

A lógica principal do sistema funciona corretamente, permitindo cadastro, listagem e busca de clientes.

Entretanto, algumas brechas de validação ainda existem:

* Clientes duplicados podem ser cadastrados.
* Não existe limite máximo de idade.
* O sistema aceita e-mails inválidos.
* Não existe validação de nome mínimo.

Melhorias recomendadas:

* Limitar idade entre 1 e 130 anos.
* Impedir cadastros duplicados.
* Melhorar validação de e-mail.
* Impedir nomes vazios.

---

# 9. Gerenciamento de Memória e Ponteiros

O gerenciamento de memória é um dos pontos mais importantes do sistema.

Inicialmente, o vetor de clientes começa com:

```c
Cliente *clientes = NULL;
```

Quando o primeiro cadastro ocorre, o `realloc()` funciona como um `malloc()`, criando espaço na memória para armazenar o primeiro cliente.

A cada novo cadastro, o vetor é expandido dinamicamente utilizando:

```c
realloc()
```

O ponto mais importante está na forma correta utilizada para evitar perda de memória:

```c
Cliente *temp = realloc(...);

if (temp == NULL) {
    return;
}

*lista = temp;
```

Essa abordagem é considerada correta porque:

* Se o `realloc()` falhar, os dados antigos continuam preservados.
* O ponteiro original não é perdido.
* Não ocorre vazamento imediato de memória.
* O sistema continua funcionando normalmente.

Caso o programa utilizasse:

```c
lista = realloc(lista, novoTamanho);
```

e o `realloc()` falhasse, o ponteiro original seria perdido, causando:

* perda de todos os dados;
* vazamento de memória;
* falha grave no sistema.

Portanto, a implementação utilizada no projeto demonstra um gerenciamento correto e seguro da memória dinâmica.

---

# Conclusão

O sistema desenvolvido apresenta um nível acima da média para projetos acadêmicos em linguagem C. O código demonstra domínio de conceitos importantes como:

* structs;
* funções;
* ponteiros;
* alocação dinâmica;
* validação de dados;
* gerenciamento de memória.

Além disso, o uso correto do `realloc()` e do `free()` demonstra preocupação com segurança e estabilidade do sistema.

Apesar disso, ainda existem melhorias possíveis relacionadas à validação de dados, organização da arquitetura e tratamento mais robusto das entradas do usuário.

De forma geral, o projeto atende adequadamente aos requisitos propostos e demonstra uma boa aplicação das práticas fundamentais da programação em linguagem C.
