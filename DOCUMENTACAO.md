# Documentação completa — Bug Tracker em C++

> **Proposta 4 — Sistema de acompanhamento de defeitos de software**
> Arquivo-fonte: `bugtracker.cpp` · Arquivo de dados: `defeitos.txt`

Este documento explica todo o programa: o problema que ele resolve, como compilar, como o código está organizado, o papel de cada variável e de cada função, as regras de cada operação e o formato do arquivo, com exemplos tirados da execução real.

O código foi escrito usando **apenas conteúdos de lógica de programação**: variáveis, constantes, `if`/`else`, `switch`, laços `for`, `while` e `do-while`, funções, vetores, matriz, `struct` e leitura de arquivo com `ifstream`.

---

## Sumário

1. [Visão geral](#1-visão-geral)
2. [Como compilar e executar](#2-como-compilar-e-executar)
3. [Organização do código](#3-organização-do-código)
4. [Bibliotecas](#4-bibliotecas)
5. [Constantes e vetores de nomes](#5-constantes-e-vetores-de-nomes)
6. [Struct, vetor do cadastro e matriz](#6-struct-vetor-do-cadastro-e-matriz)
7. [Ciclo de vida de um defeito](#7-ciclo-de-vida-de-um-defeito)
8. [Funções de apoio](#8-funções-de-apoio)
9. [Funcionalidades (requisitos 1 a 11)](#9-funcionalidades-requisitos-1-a-11)
10. [Atividade obrigatória com matriz](#10-atividade-obrigatória-com-matriz)
11. [Atividade obrigatória com leitura de arquivo](#11-atividade-obrigatória-com-leitura-de-arquivo)
12. [Relatório e desafio adicional](#12-relatório-e-desafio-adicional)
13. [Menu e função main](#13-menu-e-função-main)
14. [Conteúdos de lógica usados em cada parte](#14-conteúdos-de-lógica-usados-em-cada-parte)
15. [Mapa requisito → função](#15-mapa-requisito--função)
16. [Roteiro de teste / demonstração](#16-roteiro-de-teste--demonstração)
17. [Limitações](#17-limitações)

---

## 1. Visão geral

Durante os testes de uma aplicação, os analistas encontram **defeitos** (falhas). Antes de a versão ser entregue, cada defeito precisa ser:

1. **registrado** (o que aconteceu, em qual módulo e qual a gravidade);
2. **atribuído** a um responsável pela correção;
3. **corrigido**;
4. **retestado** pelo analista;
5. **encerrado** (se passou no reteste) ou **reaberto** (se falhou ou se voltou a acontecer).

O programa é um menu no console que guarda os defeitos na memória e controla essas etapas. Ele **não deixa** fazer operações fora de ordem (por exemplo, encerrar um defeito que não foi aprovado no reteste), emite **alertas** dos defeitos críticos e gera um **relatório** com a matriz de módulos × severidades.

---

## 2. Como compilar e executar

```bash
g++ -o bugtracker bugtracker.cpp
./bugtracker          # no Windows: bugtracker.exe
```

Em IDEs (Dev-C++, Code::Blocks, VS Code), crie um projeto de console, cole o código e execute. O arquivo `defeitos.txt` precisa estar na **pasta onde o programa roda** para a opção 12 funcionar.

---

## 3. Organização do código

O arquivo está dividido em 4 partes, nesta ordem:

| Parte | O que tem |
|---|---|
| Declarações | Bibliotecas, constante `MAX`, vetores de nomes, `struct Defeito`, vetor `lista`, `total` e a matriz `defeitos` |
| Funções de apoio | Ler número, ler texto, procurar em vetor, converter texto em número, buscar defeito, mostrar defeito |
| Funcionalidades | Uma função para cada requisito (1 a 11) |
| Menu (`main`) | Mostra as opções e chama a função escolhida |

As funções aparecem **antes** de quem as usa. Por isso as funções de apoio vêm primeiro e o `main` vem por último.

---

## 4. Bibliotecas

| Biblioteca | Para que é usada |
|---|---|
| `<iostream>` | `cout` (mostrar na tela) e `cin` (ler do teclado) |
| `<fstream>` | `ifstream`, para ler o arquivo `defeitos.txt` |
| `<string>` | O tipo `string` (textos) |
| `<iomanip>` | `setw` (alinha as colunas da matriz) e `setprecision` (1 casa decimal na porcentagem) |
| `<cstdlib>` | `exit`, para encerrar o programa se a entrada do teclado acabar |

---

## 5. Constantes e vetores de nomes

```cpp
const int MAX = 50;
string MODULOS[4]     = {"Login", "Cadastro", "Pagamento", "Relatorios"};
string SEVERIDADES[3] = {"Baixa", "Media", "Critica"};
string STATUS[7]      = {"Novo", "Em correcao", "Aguardando teste", "Aprovado",
                         "Reprovado", "Encerrado", "Reaberto"};
```

- **`MAX`**: quantidade máxima de defeitos que o cadastro aceita (50).
- **`MODULOS`**: a **posição** do módulo no vetor é usada como número. O defeito guarda `modulo = 2` e o nome é obtido com `MODULOS[2]`, que é `"Pagamento"`. Essa posição também é a **linha** do módulo na matriz.
- **`SEVERIDADES`**: severidade 1 fica na posição 0, a 2 na posição 1 e a 3 na posição 2. Por isso o código usa `SEVERIDADES[severidade - 1]`.
- **`STATUS`**: os 7 status possíveis. É usado para validar o status lido do arquivo e para contar defeitos por status no relatório.

| Severidade | Posição no vetor / coluna da matriz | Nome |
|---|---|---|
| 1 | 0 | Baixa |
| 2 | 1 | Media |
| 3 | 2 | Critica |

---

## 6. Struct, vetor do cadastro e matriz

### 6.1 `struct Defeito`

Agrupa os dados de **um** defeito:

| Campo | Tipo | Significado |
|---|---|---|
| `codigo` | `int` | Identificador único (não pode repetir) |
| `modulo` | `int` | Posição no vetor `MODULOS` (0 a 3) |
| `descricao` | `string` | Resumo do problema |
| `severidade` | `int` | 1 = Baixa, 2 = Média, 3 = Crítica |
| `status` | `string` | Situação atual (um dos 7 status) |
| `responsavel` | `string` | Quem está corrigindo (vazio até ser atribuído) |
| `correcao` | `string` | O que foi feito para corrigir (vazio até a correção) |
| `reaberturas` | `int` | Quantas vezes o defeito foi reaberto |

### 6.2 Vetor `lista` e contador `total`

```cpp
Defeito lista[MAX];   // vetor com até 50 defeitos
int total = 0;        // quantos estão cadastrados
```

- Os defeitos ficam em `lista[0]`, `lista[1]`, ..., `lista[total - 1]`.
- Para **cadastrar**, o novo defeito vai para `lista[total]` (a próxima posição livre) e depois `total++`.
- Quando `total == MAX`, o cadastro está cheio.

### 6.3 Matriz `int defeitos[4][3]`

```
               coluna 0   coluna 1   coluna 2
               (Baixa)    (Media)    (Critica)
linha 0 Login
linha 1 Cadastro
linha 2 Pagamento
linha 3 Relatorios
```

Cada célula guarda **quantos** defeitos existem naquele módulo com aquela severidade. Exemplo: `defeitos[2][2]` é a quantidade de defeitos **críticos** do módulo **Pagamento**. A matriz é montada no relatório (seção 10).

---

## 7. Ciclo de vida de um defeito

```
Novo --atribuir--> Em correcao --correcao--> Aguardando teste --reteste--> Aprovado --encerrar--> Encerrado
                        ^                                            \--> Reprovado
                        |                                                    |
                    atribuir                                              reabrir
                        |                                                    v
                     Reaberto <------------------- reabrir (recorrente) --- Encerrado
```

| Operação | Status exigido | Status depois |
|---|---|---|
| Cadastrar | — | Novo |
| Atribuir responsável | Novo ou Reaberto | Em correcao |
| Registrar correção | Em correcao | Aguardando teste |
| Registrar reteste | Aguardando teste | Aprovado ou Reprovado |
| Encerrar | Aprovado | Encerrado |
| Reabrir | Reprovado ou Encerrado | Reaberto (e `reaberturas++`) |
| Alterar dados | Qualquer um, menos Encerrado | (não muda) |

Se o status não for o exigido, a operação é **recusada** e o programa mostra o status atual.

---

## 8. Funções de apoio

### 8.1 `int lerNumero(string msg, int min, int max)`

Mostra `msg`, lê um número e **repete até** ele estar entre `min` e `max`.

```cpp
while (true) {
    cout << msg;
    if (cin >> n) {                  // conseguiu ler um número
        cin.ignore(1000, '\n');      // descarta o Enter que sobrou
        if (n >= min && n <= max) return n;
    } else {                         // digitou letra
        if (cin.eof()) exit(0);      // a entrada acabou
        cin.clear();                 // tira o cin do estado de erro
        cin.ignore(1000, '\n');      // descarta o que foi digitado
    }
    cout << "  Valor invalido! ...";
}
```

- **Por que `cin.ignore`?** Depois de `cin >> n`, o Enter fica guardado. Se não for descartado, o próximo `getline` leria uma linha vazia.
- **Por que `cin.clear`?** Quando o usuário digita uma letra, o `cin` entra em estado de erro e para de ler. O `clear` volta o `cin` ao normal.

Exemplo:
```
Opcao: x
  Valor invalido! Digite de 0 a 12.
Opcao: 15
  Valor invalido! Digite de 0 a 12.
Opcao: 2
```

### 8.2 `string lerTexto(string msg)`

Lê uma linha inteira com `getline` (aceita espaços) e repete com `do-while` enquanto o texto estiver vazio.

### 8.3 `int posicao(string vetor[], int tamanho, string texto)`

Percorre o vetor com `for` e devolve a posição onde `texto` está, ou `-1` se não encontrar. É usada para validar o módulo e o status lidos do arquivo.

```
posicao(MODULOS, 4, "Pagamento")  ->  2
posicao(MODULOS, 4, "Estoque")    -> -1
```

### 8.4 `int textoParaNumero(string t)`

Converte um texto em número **dígito por dígito**. Devolve `-1` se o texto estiver vazio, tiver mais de 9 caracteres ou tiver algo que não seja dígito.

```cpp
n = n * 10 + (t[i] - '0');
```

- `t[i] - '0'` transforma o caractere em número (`'5' - '0'` = 5).
- Para `"105"`: n = 0 → 1 → 10 → 105.

| Texto | Resultado |
|---|---|
| `"105"` | 105 |
| `"abc"` | -1 |
| `"12a"` | -1 |
| `""` | -1 |

### 8.5 `int buscar(int codigo)`

Busca sequencial: percorre `lista[0]` até `lista[total - 1]` e devolve a posição do defeito com aquele código, ou `-1`. Usada para evitar códigos repetidos e para achar um defeito.

### 8.6 `int pedirDefeito()`

Junta três passos que quase todas as operações precisam:
1. se não há defeitos, avisa e devolve `-1`;
2. pede o código;
3. busca; se não achar, avisa e devolve `-1`.

### 8.7 `void mostrar(Defeito d)`

Mostra a ficha de um defeito:
```
  Codigo......: 200
  Modulo......: Pagamento
  Descricao...: Tela trava
  Severidade..: 3 (Critica)
  Status......: Novo
  Responsavel.:
  Correcao....:
  Reaberturas.: 0
```

---

## 9. Funcionalidades (requisitos 1 a 11)

Todas as operações sobre um defeito existente seguem o mesmo modelo:

```cpp
int i = pedirDefeito();          // acha o defeito
if (i == -1) return;             // não achou: volta ao menu
if (lista[i].status != "...") {  // confere o status
    cout << "...";               // recusa e mostra o status atual
    return;
}
// faz a alteração em lista[i]
```

### 9.1 `cadastrarDefeito()` — requisito 1

1. Se `total == MAX` → `Cadastro cheio (50 defeitos).`
2. Lê o código. Se já existe → `Ja existe um defeito com esse codigo.`
3. Lê o módulo (1 a 4, guardado como 0 a 3), a descrição e a severidade (1 a 3).
4. Define `status = "Novo"`, responsável e correção vazios, `reaberturas = 0`.
5. Guarda em `lista[total]` e faz `total++`.

```
Codigo: 200
Modulos: 1-Login  2-Cadastro  3-Pagamento  4-Relatorios
Modulo: 3
Descricao: Tela trava
Severidade (1-Baixa 2-Media 3-Critica): 3
  Defeito cadastrado com status Novo.
```

### 9.2 `consultarDefeito()` — requisito 2

Pede o código e chama `mostrar`.

### 9.3 `listarDefeitos()` — extra

Mostra todos os defeitos, um por linha:
```
  101 | Login | Sev 2 | Novo | Senha aceita com espacos no final
  102 | Login | Sev 3 | Em correcao | Bloqueio apos 3 tentativas nao funciona
```

### 9.4 `atribuirDefeito()` — requisito 3

Só aceita **Novo** ou **Reaberto**. Lê o responsável e muda para **Em correcao**.

### 9.5 `registrarCorrecao()` — requisito 4

Só aceita **Em correcao**. Lê o que foi corrigido e muda para **Aguardando teste**.

### 9.6 `executarReteste()` — requisito 5

Só aceita **Aguardando teste**. Lê `1` (Aprovado) ou `2` (Reprovado) e usa `if/else` para definir o novo status.

### 9.7 `encerrarDefeito()` — requisito 6

Só aceita **Aprovado**. Muda para **Encerrado**.
```
Codigo do defeito: 101
  So pode encerrar com reteste Aprovado. Status atual: Novo
```

### 9.8 `reabrirDefeito()` — requisito 7

Só aceita **Reprovado** (a correção falhou) ou **Encerrado** (o defeito voltou a acontecer, ou seja, é recorrente). Muda para **Reaberto** e soma 1 em `reaberturas`.

### 9.9 `alterarDefeito()` — requisito 8

Recusa se o status for **Encerrado**. Mostra `1-Modulo 2-Descricao 3-Severidade` e usa `switch` para alterar o campo escolhido.

### 9.10 `verificarCriticos()` — requisito 9

Percorre a lista e mostra os defeitos com **severidade 3** que **não** estão encerrados:
```
  [ALERTA] 102 | Login | Em correcao | Bloqueio apos 3 tentativas nao funciona
  [ALERTA] 103 | Cadastro | Novo | CPF invalido aceito no formulario
  [ALERTA] 105 | Pagamento | Reprovado | Cobranca duplicada ao clicar duas vezes
  [ALERTA] 109 | Pagamento | Novo | Timeout no gateway nao exibe aviso
  Criticos pendentes: 4
```

### 9.11 `gerarRelatorioDefeitos()` — requisito 10

Ver seções 10 e 12.

### 9.12 `importarDefeitosArquivo()` — requisito 11

Ver seção 11.

---

## 10. Atividade obrigatória com matriz

### 10.1 Montando a matriz (laços aninhados)

```cpp
for (int m = 0; m < 4; m++)          // cada linha (módulo)
    for (int s = 0; s < 3; s++)      // cada coluna (severidade)
        defeitos[m][s] = 0;          // zera a célula

for (int i = 0; i < total; i++)      // cada defeito
    defeitos[lista[i].modulo][lista[i].severidade - 1]++;
```

O laço de fora roda 4 vezes e, em cada volta, o de dentro roda 3 vezes: 4 × 3 = 12 células zeradas. Depois, cada defeito soma 1 na célula do seu módulo e da sua severidade.

A matriz é montada **toda vez** que o relatório é gerado, então sempre mostra os dados atuais, mesmo depois de alterar módulo ou severidade de um defeito.

### 10.2 Totais por módulo e por severidade

```cpp
int totalSeveridade[3] = {0, 0, 0};
for (int m = 0; m < 4; m++) {
    int totalModulo = 0;
    for (int s = 0; s < 3; s++) {
        totalModulo += defeitos[m][s];        // soma da linha
        totalSeveridade[s] += defeitos[m][s]; // soma da coluna
    }
}
```

`totalModulo` volta a 0 a cada módulo. `totalSeveridade` vai acumulando as três colunas durante todo o laço.

**Teste de mesa** com o `defeitos.txt` de exemplo:

| m | s | `defeitos[m][s]` | `totalModulo` | `totalSeveridade` (B, M, C) |
|---|---|---|---|---|
| 0 Login | 0, 1, 2 | 0, 1, 1 | 2 | 0, 1, 1 |
| 1 Cadastro | 0, 1, 2 | 1, 0, 1 | 2 | 1, 1, 2 |
| 2 Pagamento | 0, 1, 2 | 0, 1, 2 | 3 | 1, 2, 4 |
| 3 Relatorios | 0, 1, 2 | 1, 1, 0 | 2 | 2, 3, 4 |

Saída real:
```
Modulo         Baixa   Media Critica   Total
Login              0       1       1       2
Cadastro           1       0       1       2
Pagamento          0       1       2       3
Relatorios         1       1       0       2
Total              2       3       4       9
```

`setw(8)` reserva 8 espaços para cada número, alinhando as colunas.

### 10.3 Módulo com mais falhas críticas

É o algoritmo clássico de **encontrar o maior valor**, aplicado à coluna 2 (Crítica):

```cpp
int maior = 0;                              // começa supondo que o módulo 0 é o maior
for (int m = 1; m < 4; m++)
    if (defeitos[m][2] > defeitos[maior][2])
        maior = m;                          // achou um maior: guarda a posição
```

Se o maior valor for 0, mostra `Nenhuma falha critica.`. Senão, mostra `Modulo com mais falhas criticas: Pagamento (2)`. Em caso de empate, fica o primeiro módulo encontrado.

---

## 11. Atividade obrigatória com leitura de arquivo

### 11.1 Formato

Uma linha por defeito, campos separados por `;`. A primeira linha pode ser um cabeçalho:
```
codigo;modulo;descricao;severidade;status
101;Login;Senha aceita com espacos no final;2;Novo
```

### 11.2 Passo a passo

1. Abre o arquivo com `ifstream arquivo("defeitos.txt");`. Se não abrir, mostra `Nao foi possivel abrir defeitos.txt...` e volta ao menu, que continua funcionando.
2. Lê linha por linha com `while (getline(arquivo, linha))`.
3. Remove o `'\r'` do final (arquivos salvos no Windows terminam as linhas assim).
4. Pula linhas vazias e o cabeçalho (primeira linha contendo `"codigo"`).
5. **Separa os campos** percorrendo a linha caractere por caractere:
   ```cpp
   string campo[5];
   int n = 0;                       // em qual campo estamos
   for (int c = 0; c < (int)linha.size(); c++) {
       if (linha[c] == ';') n++;    // achou ';': passa para o próximo campo
       else if (n < 5) campo[n] += linha[c];  // senão, junta a letra no campo atual
   }
   ```
   Uma linha correta tem 4 `;`, então no final `n` vale 4.
6. **Valida** com uma sequência de `if / else if`. A primeira regra que falhar define o motivo:

   | Ordem | Regra | Motivo exibido |
   |---|---|---|
   | 1 | Tem exatamente 5 campos (`n == 4`) | `precisa ter 5 campos` |
   | 2 | Código é número positivo | `codigo invalido` |
   | 3 | Código ainda não existe | `codigo duplicado` |
   | 4 | Módulo está no vetor `MODULOS` | `modulo invalido` |
   | 5 | Descrição não está vazia | `descricao vazia` |
   | 6 | Severidade entre 1 e 3 | `severidade invalida` |
   | 7 | Status está no vetor `STATUS` | `status invalido` |
   | 8 | Cadastro não está cheio | `cadastro cheio` |

7. Linha válida: monta um `Defeito`, guarda em `lista[total]` e faz `total++`. Se o status for `Reaberto`, começa com `reaberturas = 1`.
8. No final, mostra o resumo.

### 11.3 O arquivo de exemplo

| Linha | Resultado |
|---|---|
| 1 | Cabeçalho (pulada) |
| 2 a 10 | Importadas (códigos 101 a 109) |
| 11 `abc;...` | Rejeitada: código inválido |
| 12 `110;Estoque;...` | Rejeitada: módulo inválido |
| 13 `111;...;5;...` | Rejeitada: severidade inválida |
| 14 `112;...;Pendente` | Rejeitada: status inválido |
| 15 `101;...` | Rejeitada: código duplicado |

Saída real:
```
  Linha 11 rejeitada: codigo invalido
  Linha 12 rejeitada: modulo invalido
  Linha 13 rejeitada: severidade invalida
  Linha 14 rejeitada: status invalido
  Linha 15 rejeitada: codigo duplicado
  Resumo: 9 importados, 5 rejeitados. Total no cadastro: 9
```

Se o arquivo for importado de novo, todas as linhas são rejeitadas como duplicadas, então não há duplicidade.

O módulo e o status precisam estar escritos **exatamente** como nos vetores (por exemplo `Em correcao`, sem acento).

---

## 12. Relatório e desafio adicional

`gerarRelatorioDefeitos()` mostra, nesta ordem:

1. **A matriz** com os totais por módulo e por severidade (seção 10).
2. **O módulo com mais falhas críticas.**
3. **A quantidade por status**: para cada um dos 7 status, conta quantos defeitos estão nele (um laço dentro do outro):
   ```
   Por status:
     Novo: 3
     Em correcao: 1
     Aguardando teste: 1
     Aprovado: 1
     Reprovado: 1
     Encerrado: 1
     Reaberto: 1
   ```
4. **Desafio adicional — proporção de reabertura**: conta quantos defeitos têm `reaberturas > 0` e calcula a porcentagem:
   ```
   porcentagem = reabertos * 100.0 / total
   ```
   O `100.0` (com ponto) faz a conta ter casas decimais. Sem ele, `1 * 100 / 9` daria 11, sem decimais. `fixed << setprecision(1)` mostra uma casa decimal:
   ```
   Reabertos: 1 de 9 (11.1%)
   ```

---

## 13. Menu e função main

```cpp
do {
    // mostra as opções
    opcao = lerNumero("Opcao: ", 0, 12);
    switch (opcao) {
        case 1: cadastrarDefeito(); break;
        ...
        case 12: importarDefeitosArquivo(); break;
    }
} while (opcao != 0);
```

- O `do-while` mostra o menu pelo menos uma vez e repete até a opção 0.
- `lerNumero` só aceita 0 a 12, então não chega opção inválida ao `switch`.

| Opção | Função |
|---|---|
| 1 | `cadastrarDefeito()` |
| 2 | `consultarDefeito()` |
| 3 | `listarDefeitos()` |
| 4 | `atribuirDefeito()` |
| 5 | `registrarCorrecao()` |
| 6 | `executarReteste()` |
| 7 | `encerrarDefeito()` |
| 8 | `reabrirDefeito()` |
| 9 | `alterarDefeito()` |
| 10 | `verificarCriticos()` |
| 11 | `gerarRelatorioDefeitos()` |
| 12 | `importarDefeitosArquivo()` |
| 0 | Sair |

---

## 14. Conteúdos de lógica usados em cada parte

| Conteúdo | Onde aparece |
|---|---|
| Constante | `MAX` |
| Vetor | `MODULOS`, `SEVERIDADES`, `STATUS`, `lista`, `campo[5]`, `totalSeveridade[3]` |
| Matriz | `defeitos[4][3]` |
| Struct (registro) | `Defeito` |
| `if` / `else if` / `else` | Regras de status, validações do arquivo |
| `switch` | Menu e submenu de alteração |
| `for` | Buscas, contagens, separação dos campos |
| Laços aninhados | Montagem e totais da matriz, contagem por status |
| `while` | Leitura do arquivo linha por linha, `lerNumero` |
| `do-while` | Menu, `lerTexto` |
| Funções com parâmetro e retorno | `lerNumero`, `posicao`, `textoParaNumero`, `buscar` |
| Funções sem retorno (`void`) | Todas as funcionalidades |
| Contador | `total`, `qtd`, `importados`, `rejeitados` |
| Acumulador | `totalModulo`, `totalSeveridade` |
| Busca sequencial | `buscar`, `posicao` |
| Maior valor | Módulo com mais falhas críticas |
| Leitura de arquivo | `ifstream`, `getline` |

---

## 15. Mapa requisito → função

| # | Requisito | Função |
|---|---|---|
| 1 | Cadastrar defeito com status Novo | `cadastrarDefeito()` |
| 2 | Consultar defeito | `consultarDefeito()` |
| 3 | Atribuir responsável → Em correção | `atribuirDefeito()` |
| 4 | Registrar correção → Aguardando teste | `registrarCorrecao()` |
| 5 | Registrar reteste (Aprovado/Reprovado) | `executarReteste()` |
| 6 | Encerrar só com reteste aprovado | `encerrarDefeito()` |
| 7 | Reabrir reprovado ou recorrente | `reabrirDefeito()` |
| 8 | Alterar defeito não encerrado | `alterarDefeito()` |
| 9 | Alertas de críticos não encerrados | `verificarCriticos()` |
| 10 | Relatório por módulo, severidade e status | `gerarRelatorioDefeitos()` |
| 11 | Ler `defeitos.txt` | `importarDefeitosArquivo()` |
| — | Matriz `defeitos[4][3]` com laços aninhados | `gerarRelatorioDefeitos()` |
| — | Desafio: proporção de reabertura | `gerarRelatorioDefeitos()` |

---

## 16. Roteiro de teste / demonstração

| Passo | Opção | Entrada | Resultado esperado |
|---|---|---|---|
| 1 | 12 | — | 9 importados, 5 rejeitados com o motivo |
| 2 | 3 | — | Lista com 9 defeitos |
| 3 | 11 | — | Matriz, Pagamento com mais críticos (2), 11.1% reabertos |
| 4 | 10 | — | 4 alertas (102, 103, 105, 109) |
| 5 | 7 | `101` | Recusado: precisa de reteste Aprovado |
| 6 | 4 | `105` | Recusado: status Reprovado |
| 7 | 8 | `105` | Reaberto |
| 8 | 4 | `105`, `Ana` | Em correcao |
| 9 | 5 | `105`, `Ajuste` | Aguardando teste |
| 10 | 6 | `105`, `1` | Aprovado |
| 11 | 7 | `105` | Encerrado |
| 12 | 9 | `105` | Recusado: encerrado não pode ser alterado |
| 13 | 8 | `105` | Reaberto de novo (recorrente) |
| 14 | 1 | `200`, `3`, `Tela trava`, `3` | Cadastrado como Novo |
| 15 | 1 | `200` | Recusado: código já existe |
| 16 | 11 | — | Pagamento com 3 críticos, 2 de 10 reabertos (20.0%) |
| 17 | 12 | — | Tudo rejeitado como duplicado |
| 18 | — | Renomear o arquivo e usar a opção 12 | Mensagem de erro; o menu continua |
| 19 | 0 | — | Sai do programa |

---

## 17. Limitações

1. **Os dados ficam só na memória**: ao sair, os cadastros e alterações feitos pelo menu são perdidos.
2. **Capacidade de 50 defeitos**, definida pela constante `MAX`.
3. **Módulos fixos** (4), porque a matriz tem tamanho fixo `[4][3]`.
4. **Arquivo exige grafia exata** de módulo e status (sem acento, com maiúsculas iguais às dos vetores).
5. **Defeitos importados não têm responsável nem correção**, porque o arquivo não tem esses campos.
