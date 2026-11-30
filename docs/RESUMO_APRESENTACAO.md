# Bug Tracker em C++ — Resumo para estudo e apresentação

> Material da equipe para estudar o código e preparar a apresentação. A versão em PDF, com o diagrama do ciclo de vida, está em [Resumo_Bug_Tracker.pdf](Resumo_Bug_Tracker.pdf).

## 1. O sistema em 1 minuto

O Bug Tracker é um programa de console em C++ que registra os defeitos encontrados nos testes de um software e acompanha cada um até ser corrigido, retestado e encerrado.

**Frase de abertura para a apresentação:**

> "Nosso sistema guarda até 50 defeitos em um vetor de struct. Cada defeito passa por status em ordem: Novo, Em correção, Aguardando teste, Aprovado ou Reprovado, e Encerrado. O programa não deixa pular etapas. Ele também lê defeitos de um arquivo texto, mostra alertas dos críticos e gera um relatório com uma matriz de 4 módulos por 3 severidades."

**Números para decorar:**

| Item | Valor |
| --- | --- |
| Linhas de código | 422 |
| Capacidade do cadastro (`MAX`) | 50 defeitos |
| Módulos | 4 (Login, Cadastro, Pagamento, Relatorios) |
| Severidades | 3 (1 Baixa, 2 Média, 3 Crítica) |
| Status possíveis | 7 |
| Opções do menu | 12 + Sair |
| Matriz | `int defeitos[4][3]` |
| Arquivo | `defeitos.txt`, campos separados por `;` |

**Conteúdos de lógica usados:** constante, vetor, matriz, `struct`, `if`/`else`, `switch`, `for`, `while`, `do-while`, laços aninhados, funções com e sem retorno, contador, acumulador, busca sequencial, maior valor e leitura de arquivo com `ifstream`.

## 2. Estrutura de dados

Todos os dados ficam em variáveis globais: um vetor de `struct` com até 50 defeitos, um contador `total` e a matriz.

**Vetores de nomes:** a posição no vetor é usada como número.

```cpp
string MODULOS[4] = {"Login", "Cadastro", "Pagamento", "Relatorios"};
string SEVERIDADES[3] = {"Baixa", "Media", "Critica"};
string STATUS[7] = {"Novo", "Em correcao", "Aguardando teste", "Aprovado", "Reprovado", "Encerrado", "Reaberto"};
```

- O defeito guarda `modulo = 2`, e o nome sai de `MODULOS[2]`, que é `"Pagamento"`.
- A severidade vai de 1 a 3, mas o vetor começa em 0. Por isso o código usa `SEVERIDADES[severidade - 1]`.

**`struct Defeito`** agrupa os dados de um defeito:

| Campo | Tipo | Guarda |
| --- | --- | --- |
| `codigo` | `int` | ID único |
| `modulo` | `int` | Posição em `MODULOS` (0 a 3) |
| `descricao` | `string` | Resumo da falha |
| `severidade` | `int` | 1, 2 ou 3 |
| `status` | `string` | Situação atual |
| `responsavel` | `string` | Quem corrige |
| `correcao` | `string` | O que foi corrigido |
| `reaberturas` | `int` | Vezes que foi reaberto |

**Cadastro:**

```cpp
Defeito lista[MAX];  // MAX = 50
int total = 0;       // quantos estão cadastrados
```

- Os defeitos ocupam `lista[0]` até `lista[total - 1]`.
- Para cadastrar: `lista[total] = d;` e depois `total++;`.
- Cadastro cheio quando `total == MAX`.

**Matriz** `int defeitos[4][3]`: linha = módulo, coluna = severidade - 1. Cada célula conta quantos defeitos há naquela combinação. Exemplo: `defeitos[2][2]` = defeitos críticos de Pagamento.

## 3. Ciclo de vida dos status

Cada operação só funciona em um status específico. Se o status estiver errado, o programa recusa e mostra o status atual. O número em cada seta é a opção do menu.

```
         4 atribuir        5 corrigir             6 aprovado
  Novo ------------> Em correcao ------> Aguardando teste ------> Aprovado
                         ^                       |                    |
              4 atribuir |                       | 6 reprovado        | 7 encerrar
                         |      8 reabrir        v                    v
                      Reaberto <---------- Reprovado              Encerrado
                         ^                                            |
                         +-------------- 8 reabrir (recorrente) ------+
```

| Operação | Só funciona se o status for | Status depois |
| --- | --- | --- |
| 4 Atribuir | Novo ou Reaberto | Em correcao |
| 5 Registrar correção | Em correcao | Aguardando teste |
| 6 Reteste | Aguardando teste | Aprovado ou Reprovado |
| 7 Encerrar | Aprovado | Encerrado |
| 8 Reabrir | Reprovado ou Encerrado | Reaberto |
| 9 Alterar | Qualquer um, menos Encerrado | (não muda) |

## 4. Funções

O código tem 6 funções de apoio, usadas por todas as outras, e 12 funcionalidades, uma para cada opção do menu.

**Funções de apoio**

| Função | O que faz | Lógica usada |
| --- | --- | --- |
| `lerNumero(msg, min, max)` | Lê um número e repete até estar entre `min` e `max` | `while(true)`, `if`, `cin.clear` e `cin.ignore` para letra digitada |
| `lerTexto(msg)` | Lê uma linha e repete se vier vazia | `do-while`, `getline` |
| `posicao(vetor, tamanho, texto)` | Devolve a posição do texto no vetor, ou -1 | Busca sequencial com `for` |
| `textoParaNumero(t)` | Converte texto em número, dígito por dígito, ou -1 | `for`, `n = n * 10 + (t[i] - '0')` |
| `buscar(codigo)` | Devolve a posição do defeito na lista, ou -1 | Busca sequencial |
| `pedirDefeito()` | Pede o código e devolve a posição, já avisando se não existir | Reaproveita `lerNumero` e `buscar` |

**Funcionalidades**

| Opção | Função | Regra principal |
| --- | --- | --- |
| 1 | `cadastrarDefeito()` | Bloqueia se cheio ou código repetido; começa como Novo |
| 2 | `consultarDefeito()` | Mostra a ficha com `mostrar(d)` |
| 3 | `listarDefeitos()` | Um `for` mostrando uma linha por defeito |
| 4 | `atribuirDefeito()` | Só Novo ou Reaberto → Em correcao |
| 5 | `registrarCorrecao()` | Só Em correcao → Aguardando teste |
| 6 | `executarReteste()` | Só Aguardando teste → Aprovado ou Reprovado |
| 7 | `encerrarDefeito()` | Só Aprovado → Encerrado |
| 8 | `reabrirDefeito()` | Só Reprovado ou Encerrado → Reaberto, `reaberturas++` |
| 9 | `alterarDefeito()` | Recusa Encerrado; `switch` para módulo, descrição ou severidade |
| 10 | `verificarCriticos()` | Mostra severidade 3 que não está Encerrado |
| 11 | `gerarRelatorioDefeitos()` | Matriz, totais, maior crítico, contagem por status, % reabertos |
| 12 | `importarDefeitosArquivo()` | Lê, separa, valida e importa o `defeitos.txt` |

**Modelo que as opções 4 a 9 repetem:**

```cpp
int i = pedirDefeito();               // 1. acha o defeito
if (i == -1) return;                  // 2. não achou: volta ao menu
if (lista[i].status != "Aprovado") {  // 3. confere o status
    cout << "...";                    //    recusa e mostra o status atual
    return;
}
lista[i].status = "Encerrado";        // 4. faz a mudança
```

Se você entender esse modelo, entende 6 das 12 funções.

## 5. Matriz defeitos[4][3]

A matriz é montada no relatório em dois passos e usada para três cálculos, todos com laços aninhados.

**Passo 1: zerar e contar**

```cpp
for (int m = 0; m < 4; m++)        // linhas (módulos)
    for (int s = 0; s < 3; s++)    // colunas (severidades)
        defeitos[m][s] = 0;

for (int i = 0; i < total; i++)
    defeitos[lista[i].modulo][lista[i].severidade - 1]++;
```

O laço de fora roda 4 vezes e, em cada volta, o de dentro roda 3: são 12 células zeradas.

**Passo 2: totais**

- `totalModulo` (soma da linha) volta a 0 a cada módulo.
- `totalSeveridade[s]` (soma da coluna) acumula durante todo o laço.

**Passo 3: maior valor (módulo com mais críticos)**

```cpp
int maior = 0;
for (int m = 1; m < 4; m++)
    if (defeitos[m][2] > defeitos[maior][2]) maior = m;
```

Começa supondo que o módulo 0 é o maior e troca quando acha um valor maior. Em empate, fica o primeiro.

**Resultado com o `defeitos.txt` de exemplo:**

| Módulo | Baixa | Média | Crítica | Total |
| --- | --- | --- | --- | --- |
| Login | 0 | 1 | 1 | 2 |
| Cadastro | 1 | 0 | 1 | 2 |
| Pagamento | 0 | 1 | 2 | 3 |
| Relatorios | 1 | 1 | 0 | 2 |
| **Total** | 2 | 3 | 4 | 9 |

Módulo com mais falhas críticas: **Pagamento (2)**.

A matriz é recalculada toda vez que o relatório roda, então sempre mostra os dados atuais.

## 6. Leitura do arquivo defeitos.txt

A função `importarDefeitosArquivo()` abre o arquivo com `ifstream`, lê linha por linha, separa os 5 campos, valida e guarda só as linhas corretas.

**Formato de cada linha:** `codigo;modulo;descricao;severidade;status`

1. `ifstream arquivo("defeitos.txt");` — se `!arquivo.is_open()`, mostra o erro e volta ao menu, que continua funcionando.
2. `while (getline(arquivo, linha))` — lê uma linha por volta.
3. Remove o `'\r'` do final (arquivo salvo no Windows).
4. Pula linha vazia e o cabeçalho (primeira linha com "codigo").
5. Separa os campos caractere por caractere:

```cpp
string campo[5];
int n = 0;
for (int c = 0; c < (int)linha.size(); c++) {
    if (linha[c] == ';') n++;               // achou ';': próximo campo
    else if (n < 5) campo[n] += linha[c];   // junta a letra no campo atual
}
```

Uma linha certa tem 4 `;`, então no fim `n` vale 4.

6. Valida com `if / else if`. A primeira regra que falhar vira o motivo:

| Ordem | Regra | Mensagem |
| --- | --- | --- |
| 1 | `n == 4` (5 campos) | precisa ter 5 campos |
| 2 | Código numérico e positivo | codigo invalido |
| 3 | Código ainda não existe | codigo duplicado |
| 4 | Módulo está em `MODULOS` | modulo invalido |
| 5 | Descrição não vazia | descricao vazia |
| 6 | Severidade de 1 a 3 | severidade invalida |
| 7 | Status está em `STATUS` | status invalido |
| 8 | `total < MAX` | cadastro cheio |

7. Linha válida: monta o `Defeito`, faz `lista[total] = d; total++;`.
8. No fim: `Resumo: 9 importados, 5 rejeitados. Total no cadastro: 9`.

O arquivo de exemplo tem 9 linhas válidas e 5 inválidas de propósito (código `abc`, módulo `Estoque`, severidade `5`, status `Pendente` e código `101` repetido). Importar duas vezes não duplica nada: na segunda vez, tudo é rejeitado como duplicado.

## 7. Roteiro da apresentação

Em cerca de 5 minutos dá para mostrar todos os requisitos rodando, nesta ordem:

1. **Abertura** — fale a frase da seção 1 e mostre o topo do código (constantes, `struct`, vetor e matriz).
2. **Opção 12 (importar)** — 9 importados e 5 rejeitados, cada um com o motivo. Explique a separação dos campos pelo `;`.
3. **Opção 3 (listar)** — os 9 defeitos carregados.
4. **Opção 11 (relatório)** — a matriz, os totais, Pagamento com mais críticos e 11.1% reabertos. Explique os laços aninhados.
5. **Opção 10 (alertas)** — 4 críticos pendentes (102, 103, 105 e 109).
6. **Mostre uma regra sendo barrada** — opção 7 com o código `101`: "So pode encerrar com reteste Aprovado".
7. **Ciclo completo com o defeito 105:**
    1. opção 8 (reabrir): Reprovado → Reaberto
    2. opção 4 (atribuir, `Ana`): → Em correcao
    3. opção 5 (correção): → Aguardando teste
    4. opção 6 (reteste, `1`): → Aprovado
    5. opção 7 (encerrar): → Encerrado
8. **Opção 9 no 105** — "Defeito encerrado nao pode ser alterado".
9. **Opção 1** — cadastre o `200` (Pagamento, crítico) e tente cadastrar o `200` de novo para mostrar a recusa.
10. **Opção 11 de novo** — Pagamento sobe para 3 críticos: o relatório está sempre atualizado.
11. **Fechamento** — diga que o arquivo inexistente também é tratado: o programa avisa e o menu continua.

## 8. Perguntas prováveis e respostas

Respostas curtas para falar em voz alta. Começam pelas mais básicas.

**Por que usar `struct`?** Para agrupar em uma única variável os dados diferentes de um defeito (código, módulo, descrição, severidade, status...). Sem ela, seriam 8 vetores separados.

**Como o programa sabe quantos defeitos tem?** Pela variável `total`. Ela começa em 0 e aumenta 1 a cada cadastro ou importação. Os defeitos ficam de `lista[0]` até `lista[total - 1]`.

**O que acontece quando chega a 50 defeitos?** O cadastro é bloqueado (`total == MAX`) e as linhas do arquivo passam a ser rejeitadas com "cadastro cheio".

**Por que `SEVERIDADES[severidade - 1]`?** Porque a severidade vai de 1 a 3, mas o vetor começa na posição 0.

**Para que serve a matriz?** Para contar defeitos por módulo (linha) e severidade (coluna). Com ela, os totais saem somando linhas e colunas.

**Onde estão os laços aninhados?** No relatório: para zerar a matriz, para somar os totais de linha e coluna, e para contar defeitos por status (7 status × todos os defeitos).

**Como acha o módulo com mais falhas críticas?** Algoritmo do maior valor na coluna 2: começa supondo o módulo 0 e troca sempre que encontra um valor maior.

**Como evita código duplicado?** A função `buscar` percorre a lista antes de cadastrar ou importar. Se achar o código, recusa.

**O que é busca sequencial?** Olhar o vetor do primeiro ao último elemento até achar o valor. É usada em `buscar` e em `posicao`.

**Como é feita a separação dos campos do arquivo?** Percorrendo a linha caractere por caractere: cada `;` faz passar para o próximo campo; as outras letras são juntadas no campo atual.

**Como `textoParaNumero` funciona?** Para cada dígito, faz `n = n * 10 + (t[i] - '0')`. Para "105": 1, 10, 105. Se achar algo que não é dígito, devolve -1.

**E se o arquivo não existir?** `is_open()` dá falso, o programa mostra uma mensagem e volta ao menu.

**Por que `cin.ignore` e `cin.clear`?** `ignore` descarta o Enter que sobra depois de `cin >>`, senão o próximo `getline` leria vazio. `clear` tira o `cin` do estado de erro quando o usuário digita uma letra no lugar de um número.

**Por que o menu usa `do-while`?** Porque o menu precisa aparecer pelo menos uma vez antes de testar se a opção é 0.

**Diferença entre função `void` e com retorno?** `void` só executa (as funcionalidades). Com retorno devolve um valor para quem chamou, como `buscar`, que devolve a posição ou -1.

**Por que muitas funções devolvem -1?** Porque -1 nunca é uma posição válida de vetor. Então ele serve como sinal de "não encontrado" ou "inválido".

**Por que não dá para encerrar direto um defeito Novo?** Requisito 6: só encerra com reteste Aprovado. O `if` confere o status e recusa.

**Qual a diferença entre reabrir um Reprovado e um Encerrado?** Reprovado: a correção não funcionou. Encerrado: o defeito voltou a acontecer (recorrente). Nos dois casos vira Reaberto e `reaberturas` aumenta 1.

**Como calcula a proporção de reabertura?** Conta os defeitos com `reaberturas > 0` e faz `reabertos * 100.0 / total`. O `100.0` faz a conta ter casas decimais.

**Os dados ficam salvos quando fecha o programa?** Não. Ficam só na memória. Uma melhoria seria gravar com `ofstream` no mesmo formato do `defeitos.txt`.

**Que melhorias você faria?** Salvar os dados em arquivo, guardar histórico de cada defeito e aceitar módulo e status com acento ou letras maiúsculas diferentes no arquivo.

## 9. Questionário para treinar

Responda sem olhar o gabarito no final. São 15 perguntas sobre o código.

1. Por que o programa usa uma `struct Defeito`?
   a) Para agrupar em uma única variável os dados diferentes de um defeito · b) Para ler o arquivo · c) Para deixar o programa mais rápido · d) Porque C++ não aceita vetores de string
2. Com `total = 9`, em qual posição o próximo defeito cadastrado é guardado?
   a) `lista[10]` · b) `lista[9]` · c) `lista[8]` · d) `lista[0]`
3. Por que o código escreve `SEVERIDADES[severidade - 1]`?
   a) Para evitar severidade negativa · b) Porque a severidade 3 não existe · c) Porque a severidade vai de 1 a 3 e o vetor começa em 0 · d) Para inverter a ordem
4. O que significa a célula `defeitos[2][2]`?
   a) Total de defeitos · b) Defeitos críticos do módulo Pagamento · c) Código do segundo defeito · d) Defeitos médios do Cadastro
5. No laço que zera a matriz (`m` de 0 a 3 e, dentro, `s` de 0 a 2), quantas vezes `defeitos[m][s] = 0` é executado?
   a) 7 · b) 4 · c) 3 · d) 12
6. Como o programa acha o módulo com mais falhas críticas?
   a) Ordena a matriz · b) Supõe o módulo 0 como maior e troca quando acha um valor maior na coluna Crítica · c) Soma as linhas e escolhe a maior · d) Pergunta ao usuário
7. Um defeito está Novo. O que acontece ao tentar encerrá-lo (opção 7)?
   a) O programa recusa: só encerra com reteste Aprovado · b) É encerrado normalmente · c) O programa fecha com erro · d) Vai para Reaberto
8. Quais status podem ser reabertos (opção 8)?
   a) Novo e Em correcao · b) Aprovado e Aguardando teste · c) Reprovado e Encerrado · d) Qualquer status
9. Como cada linha do arquivo é separada nos 5 campos?
   a) Com uma função split · b) Percorrendo a linha caractere por caractere: cada `;` passa para o próximo campo · c) Lendo 5 linhas seguidas · d) Usando `cin >>` cinco vezes
10. O que `textoParaNumero("12a")` devolve?
    a) 12 · b) 0 · c) -1 · d) 120
11. Por que `buscar`, `posicao` e `pedirDefeito` devolvem -1?
    a) Porque -1 nunca é posição válida de vetor, então indica "não encontrado" · b) Porque C++ exige · c) Para apagar o defeito · d) Para contar erros
12. Por que `lerNumero` usa `cin.clear()` e `cin.ignore()`?
    a) Para limpar a tela · b) Para apagar o cadastro · c) Para tirar o `cin` do estado de erro quando se digita letra e descartar o que sobrou no teclado · d) Para ler o arquivo
13. Por que o menu usa `do-while` e não `while`?
    a) É mais rápido · b) O menu precisa aparecer pelo menos uma vez antes de testar a opção · c) `while` não funciona com `switch` · d) Não há diferença
14. Com 1 defeito reaberto entre 9, qual porcentagem o relatório mostra?
    a) 11.1% · b) 9.0% · c) 1.0% · d) 10.0%
15. O que acontece se o `defeitos.txt` não existir?
    a) O programa fecha · b) Cria um arquivo vazio · c) `is_open()` dá falso, aparece uma mensagem e o menu continua · d) Os defeitos são apagados

<details>
<summary><b>Gabarito</b> (clique para abrir)</summary>

| Pergunta | Resposta | Por quê |
| --- | --- | --- |
| 1 | a | Junta os 8 campos de um defeito em uma variável |
| 2 | b | Ocupados `lista[0]` a `lista[8]`; o novo vai em `lista[total]` |
| 3 | c | Severidade 1 fica na posição 0 |
| 4 | b | Linha 2 = Pagamento, coluna 2 = Crítica |
| 5 | d | 4 voltas × 3 voltas = 12 |
| 6 | b | Algoritmo do maior valor |
| 7 | a | Requisito 6: só encerra se Aprovado |
| 8 | c | Reprovado (correção falhou) ou Encerrado (recorrente) |
| 9 | b | `if (linha[c] == ';') n++; else campo[n] += linha[c];` |
| 10 | c | 'a' não é dígito: devolve -1 |
| 11 | a | -1 é o sinal de "não encontrado" |
| 12 | c | `clear` tira o erro, `ignore` descarta a sobra |
| 13 | b | `do-while` testa a condição no fim |
| 14 | a | 1 × 100.0 / 9 = 11.1 |
| 15 | c | `if (!arquivo.is_open())` mostra o erro e dá `return` |

</details>
