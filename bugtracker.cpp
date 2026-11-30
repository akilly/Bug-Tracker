// =====================================================================
//  PROPOSTA 4 - Bug Tracker (sistema de acompanhamento de defeitos)
//  Compilar: g++ -o bugtracker bugtracker.cpp
//
//  Caminho de um defeito (status):
//  Novo -> Em correcao -> Aguardando teste -> Aprovado  -> Encerrado
//                                          -> Reprovado -> Reaberto
//  Reaberto volta para Em correcao. Encerrado pode ser reaberto (recorrente).
// =====================================================================
#include <iostream>
#include <fstream>   // ifstream: leitura do arquivo
#include <string>
#include <iomanip>   // setw: alinhar as colunas do relatorio
#include <cstdlib>   // exit
using namespace std;

const int MAX = 50;  // quantidade maxima de defeitos no cadastro

// Vetores com os nomes. A posicao no vetor e usada como numero.
string MODULOS[4] = {"Login", "Cadastro", "Pagamento", "Relatorios"};
string SEVERIDADES[3] = {"Baixa", "Media", "Critica"};
string STATUS[7] = {"Novo", "Em correcao", "Aguardando teste", "Aprovado",
                    "Reprovado", "Encerrado", "Reaberto"};

// Registro com os dados de um defeito
struct Defeito {
    int codigo;
    int modulo;          // posicao no vetor MODULOS (0 a 3)
    string descricao;
    int severidade;      // 1 = Baixa, 2 = Media, 3 = Critica
    string status;
    string responsavel;
    string correcao;
    int reaberturas;     // quantas vezes o defeito foi reaberto
};

Defeito lista[MAX];   // vetor com todos os defeitos
int total = 0;        // quantos defeitos estao cadastrados
int defeitos[4][3];   // matriz: linha = modulo, coluna = severidade

// ---------------------- FUNCOES DE APOIO ----------------------

// Le um numero entre min e max. Repete se o usuario digitar errado.
int lerNumero(string msg, int min, int max) {
    int n;
    while (true) {
        cout << msg;
        if (cin >> n) {
            cin.ignore(1000, '\n');            // descarta o Enter que sobrou
            if (n >= min && n <= max) return n;
        } else {
            if (cin.eof()) exit(0);            // a entrada acabou: encerra
            cin.clear();                       // digitou letra: limpa o erro
            cin.ignore(1000, '\n');
        }
        cout << "  Valor invalido! Digite de " << min << " a " << max << ".\n";
    }
}

// Le um texto que nao pode ficar vazio
string lerTexto(string msg) {
    string texto;
    do {
        cout << msg;
        if (!getline(cin, texto)) exit(0);
    } while (texto == "");
    return texto;
}

// Procura um texto dentro de um vetor. Devolve a posicao ou -1.
int posicao(string vetor[], int tamanho, string texto) {
    for (int i = 0; i < tamanho; i++)
        if (vetor[i] == texto) return i;
    return -1;
}

// Converte texto em numero, digito por digito. Devolve -1 se for invalido.
int textoParaNumero(string t) {
    if (t == "" || t.size() > 9) return -1;
    int n = 0;
    for (int i = 0; i < (int)t.size(); i++) {
        if (t[i] < '0' || t[i] > '9') return -1;  // nao e digito
        n = n * 10 + (t[i] - '0');                // "105" -> 1, 10, 105
    }
    return n;
}

// Procura um defeito pelo codigo. Devolve a posicao no vetor ou -1.
int buscar(int codigo) {
    for (int i = 0; i < total; i++)
        if (lista[i].codigo == codigo) return i;
    return -1;
}

// Pede o codigo ao usuario e devolve a posicao do defeito (ou -1)
int pedirDefeito() {
    if (total == 0) {
        cout << "  Nenhum defeito cadastrado.\n";
        return -1;
    }
    int i = buscar(lerNumero("Codigo do defeito: ", 1, 999999));
    if (i == -1) cout << "  Defeito nao encontrado.\n";
    return i;
}

// Mostra todos os dados de um defeito
void mostrar(Defeito d) {
    cout << "  Codigo......: " << d.codigo << "\n";
    cout << "  Modulo......: " << MODULOS[d.modulo] << "\n";
    cout << "  Descricao...: " << d.descricao << "\n";
    cout << "  Severidade..: " << d.severidade << " (" << SEVERIDADES[d.severidade - 1] << ")\n";
    cout << "  Status......: " << d.status << "\n";
    cout << "  Responsavel.: " << d.responsavel << "\n";
    cout << "  Correcao....: " << d.correcao << "\n";
    cout << "  Reaberturas.: " << d.reaberturas << "\n";
}

// ---------------------- FUNCIONALIDADES ----------------------

// 1. Cadastra um defeito novo (sempre comeca com status Novo)
void cadastrarDefeito() {
    if (total == MAX) {
        cout << "  Cadastro cheio (" << MAX << " defeitos).\n";
        return;
    }
    Defeito d;
    d.codigo = lerNumero("Codigo: ", 1, 999999);
    if (buscar(d.codigo) != -1) {
        cout << "  Ja existe um defeito com esse codigo.\n";
        return;
    }
    cout << "Modulos: 1-Login  2-Cadastro  3-Pagamento  4-Relatorios\n";
    d.modulo = lerNumero("Modulo: ", 1, 4) - 1;
    d.descricao = lerTexto("Descricao: ");
    d.severidade = lerNumero("Severidade (1-Baixa 2-Media 3-Critica): ", 1, 3);
    d.status = "Novo";
    d.responsavel = "";
    d.correcao = "";
    d.reaberturas = 0;
    lista[total] = d;   // guarda na proxima posicao livre
    total++;
    cout << "  Defeito cadastrado com status Novo.\n";
}

// 2. Consulta um defeito pelo codigo
void consultarDefeito() {
    int i = pedirDefeito();
    if (i != -1) mostrar(lista[i]);
}

// Lista todos os defeitos, um por linha
void listarDefeitos() {
    if (total == 0) cout << "  Nenhum defeito cadastrado.\n";
    for (int i = 0; i < total; i++)
        cout << "  " << lista[i].codigo << " | " << MODULOS[lista[i].modulo]
             << " | Sev " << lista[i].severidade << " | " << lista[i].status
             << " | " << lista[i].descricao << "\n";
}

// 3. Atribui um responsavel: Novo ou Reaberto -> Em correcao
void atribuirDefeito() {
    int i = pedirDefeito();
    if (i == -1) return;
    if (lista[i].status != "Novo" && lista[i].status != "Reaberto") {
        cout << "  So pode atribuir defeito Novo ou Reaberto. Status atual: " << lista[i].status << "\n";
        return;
    }
    lista[i].responsavel = lerTexto("Responsavel: ");
    lista[i].status = "Em correcao";
    cout << "  Status alterado para Em correcao.\n";
}

// 4. Registra a correcao: Em correcao -> Aguardando teste
void registrarCorrecao() {
    int i = pedirDefeito();
    if (i == -1) return;
    if (lista[i].status != "Em correcao") {
        cout << "  O defeito precisa estar Em correcao. Status atual: " << lista[i].status << "\n";
        return;
    }
    lista[i].correcao = lerTexto("O que foi corrigido: ");
    lista[i].status = "Aguardando teste";
    cout << "  Status alterado para Aguardando teste.\n";
}

// 5. Registra o reteste: Aguardando teste -> Aprovado ou Reprovado
void executarReteste() {
    int i = pedirDefeito();
    if (i == -1) return;
    if (lista[i].status != "Aguardando teste") {
        cout << "  O defeito precisa estar Aguardando teste. Status atual: " << lista[i].status << "\n";
        return;
    }
    int resultado = lerNumero("Resultado (1-Aprovado 2-Reprovado): ", 1, 2);
    if (resultado == 1) lista[i].status = "Aprovado";
    else lista[i].status = "Reprovado";
    cout << "  Reteste registrado: " << lista[i].status << ".\n";
}

// 6. Encerra o defeito, mas so se o reteste foi aprovado
void encerrarDefeito() {
    int i = pedirDefeito();
    if (i == -1) return;
    if (lista[i].status != "Aprovado") {
        cout << "  So pode encerrar com reteste Aprovado. Status atual: " << lista[i].status << "\n";
        return;
    }
    lista[i].status = "Encerrado";
    cout << "  Defeito encerrado.\n";
}

// 7. Reabre um defeito Reprovado ou Encerrado (recorrente)
void reabrirDefeito() {
    int i = pedirDefeito();
    if (i == -1) return;
    if (lista[i].status != "Reprovado" && lista[i].status != "Encerrado") {
        cout << "  So pode reabrir defeito Reprovado ou Encerrado. Status atual: " << lista[i].status << "\n";
        return;
    }
    lista[i].status = "Reaberto";
    lista[i].reaberturas++;
    cout << "  Defeito reaberto. Atribua um responsavel para corrigir de novo.\n";
}

// 8. Altera os dados de um defeito que nao esteja encerrado
void alterarDefeito() {
    int i = pedirDefeito();
    if (i == -1) return;
    if (lista[i].status == "Encerrado") {
        cout << "  Defeito encerrado nao pode ser alterado.\n";
        return;
    }
    int op = lerNumero("Alterar: 1-Modulo 2-Descricao 3-Severidade: ", 1, 3);
    switch (op) {
        case 1:
            cout << "Modulos: 1-Login  2-Cadastro  3-Pagamento  4-Relatorios\n";
            lista[i].modulo = lerNumero("Novo modulo: ", 1, 4) - 1;
            break;
        case 2:
            lista[i].descricao = lerTexto("Nova descricao: ");
            break;
        case 3:
            lista[i].severidade = lerNumero("Nova severidade (1 a 3): ", 1, 3);
            break;
    }
    cout << "  Dados alterados.\n";
}

// 9. Alerta os defeitos criticos (severidade 3) que nao foram encerrados
void verificarCriticos() {
    int qtd = 0;
    for (int i = 0; i < total; i++) {
        if (lista[i].severidade == 3 && lista[i].status != "Encerrado") {
            cout << "  [ALERTA] " << lista[i].codigo << " | " << MODULOS[lista[i].modulo]
                 << " | " << lista[i].status << " | " << lista[i].descricao << "\n";
            qtd++;
        }
    }
    cout << "  Criticos pendentes: " << qtd << "\n";
}

// 10. Relatorio por modulo, severidade e status
void gerarRelatorioDefeitos() {
    if (total == 0) {
        cout << "  Nenhum defeito cadastrado.\n";
        return;
    }

    // Monta a matriz: zera tudo e depois conta cada defeito (lacos aninhados)
    for (int m = 0; m < 4; m++)
        for (int s = 0; s < 3; s++)
            defeitos[m][s] = 0;
    for (int i = 0; i < total; i++)
        defeitos[lista[i].modulo][lista[i].severidade - 1]++;

    // Mostra a matriz somando o total de cada linha (modulo) e coluna (severidade)
    int totalSeveridade[3] = {0, 0, 0};
    cout << "\nModulo         Baixa   Media Critica   Total\n";
    for (int m = 0; m < 4; m++) {
        int totalModulo = 0;
        cout << left << setw(12) << MODULOS[m] << right;
        for (int s = 0; s < 3; s++) {
            cout << setw(8) << defeitos[m][s];
            totalModulo += defeitos[m][s];
            totalSeveridade[s] += defeitos[m][s];
        }
        cout << setw(8) << totalModulo << "\n";
    }
    cout << left << setw(12) << "Total" << right;
    for (int s = 0; s < 3; s++) cout << setw(8) << totalSeveridade[s];
    cout << setw(8) << total << "\n";

    // Modulo com mais falhas criticas (coluna 2 da matriz)
    int maior = 0;
    for (int m = 1; m < 4; m++)
        if (defeitos[m][2] > defeitos[maior][2]) maior = m;
    if (defeitos[maior][2] == 0) cout << "\nNenhuma falha critica.\n";
    else cout << "\nModulo com mais falhas criticas: " << MODULOS[maior]
              << " (" << defeitos[maior][2] << ")\n";

    // Quantidade de defeitos em cada status
    cout << "\nPor status:\n";
    for (int s = 0; s < 7; s++) {
        int qtd = 0;
        for (int i = 0; i < total; i++)
            if (lista[i].status == STATUS[s]) qtd++;
        cout << "  " << STATUS[s] << ": " << qtd << "\n";
    }

    // Desafio adicional: proporcao de defeitos que precisaram ser reabertos
    int reabertos = 0;
    for (int i = 0; i < total; i++)
        if (lista[i].reaberturas > 0) reabertos++;
    cout << "\nReabertos: " << reabertos << " de " << total << " ("
         << fixed << setprecision(1) << reabertos * 100.0 / total << "%)\n";
}

// 11. Importa defeitos do arquivo defeitos.txt
//     Formato de cada linha: codigo;modulo;descricao;severidade;status
void importarDefeitosArquivo() {
    ifstream arquivo("defeitos.txt");
    if (!arquivo.is_open()) {
        cout << "  Nao foi possivel abrir defeitos.txt. Verifique se ele esta na pasta do programa.\n";
        return;
    }

    string linha;
    int numLinha = 0, importados = 0, rejeitados = 0;
    while (getline(arquivo, linha)) {
        numLinha++;
        // Arquivos do Windows terminam a linha com '\r': remove
        if (linha != "" && linha[linha.size() - 1] == '\r')
            linha.erase(linha.size() - 1);
        // Pula linha vazia e o cabecalho (primeira linha)
        if (linha == "" || (numLinha == 1 && linha.find("codigo") != string::npos))
            continue;

        // Separa a linha em 5 campos: a cada ';' passa para o proximo campo
        string campo[5];
        int n = 0;
        for (int c = 0; c < (int)linha.size(); c++) {
            if (linha[c] == ';') n++;
            else if (n < 5) campo[n] += linha[c];
        }

        int codigo = textoParaNumero(campo[0]);
        int modulo = posicao(MODULOS, 4, campo[1]);
        int severidade = textoParaNumero(campo[3]);

        // Valida os campos. Na primeira regra que falhar, guarda o motivo.
        string erro = "";
        if (n != 4) erro = "precisa ter 5 campos";
        else if (codigo <= 0) erro = "codigo invalido";
        else if (buscar(codigo) != -1) erro = "codigo duplicado";
        else if (modulo == -1) erro = "modulo invalido";
        else if (campo[2] == "") erro = "descricao vazia";
        else if (severidade < 1 || severidade > 3) erro = "severidade invalida";
        else if (posicao(STATUS, 7, campo[4]) == -1) erro = "status invalido";
        else if (total == MAX) erro = "cadastro cheio";

        if (erro != "") {
            cout << "  Linha " << numLinha << " rejeitada: " << erro << "\n";
            rejeitados++;
        } else {
            Defeito d;
            d.codigo = codigo;
            d.modulo = modulo;
            d.descricao = campo[2];
            d.severidade = severidade;
            d.status = campo[4];
            d.responsavel = "";
            d.correcao = "";
            d.reaberturas = 0;
            if (d.status == "Reaberto") d.reaberturas = 1;
            lista[total] = d;
            total++;
            importados++;
        }
    }
    arquivo.close();

    cout << "  Resumo: " << importados << " importados, " << rejeitados
         << " rejeitados. Total no cadastro: " << total << "\n";
}

// ---------------------- MENU ----------------------
int main() {
    int opcao;
    do {
        cout << "\n========== BUG TRACKER ==========\n"
             << " 1 - Cadastrar defeito\n"
             << " 2 - Consultar defeito\n"
             << " 3 - Listar defeitos\n"
             << " 4 - Atribuir responsavel\n"
             << " 5 - Registrar correcao\n"
             << " 6 - Registrar reteste\n"
             << " 7 - Encerrar defeito\n"
             << " 8 - Reabrir defeito\n"
             << " 9 - Alterar defeito\n"
             << "10 - Alertas de criticos\n"
             << "11 - Relatorio\n"
             << "12 - Importar defeitos.txt\n"
             << " 0 - Sair\n";
        opcao = lerNumero("Opcao: ", 0, 12);
        cout << "\n";
        switch (opcao) {
            case 1:  cadastrarDefeito(); break;
            case 2:  consultarDefeito(); break;
            case 3:  listarDefeitos(); break;
            case 4:  atribuirDefeito(); break;
            case 5:  registrarCorrecao(); break;
            case 6:  executarReteste(); break;
            case 7:  encerrarDefeito(); break;
            case 8:  reabrirDefeito(); break;
            case 9:  alterarDefeito(); break;
            case 10: verificarCriticos(); break;
            case 11: gerarRelatorioDefeitos(); break;
            case 12: importarDefeitosArquivo(); break;
        }
    } while (opcao != 0);
    return 0;
}
