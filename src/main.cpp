#include <iostream>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>
#include "grafo.h"
#include "leitura.h"
#include "verificador.h"
#include "algoritmos.h"
#include <sstream>
#include <string>
#include <vector>
#include <ctime>

using namespace std;

void imprimirCSAcademy(const Solucao &sol)
{
    for (const auto &[u, v] : sol.arestas)
    {
        cout << u << " " << v << "\n";
    }
}

// Converte "0.05,0.15,0.30" em {0.05, 0.15, 0.30}.
// Lanca excecao se algum valor estiver fora de [0, 1] ou se a lista ficar vazia.
vector<double> lerAlphas(const string &texto)
{
    vector<double> alphas;
    stringstream ss(texto);
    string item;
    while (getline(ss, item, ','))
    {
        double a = stod(item);
        if (a < 0.0 || a > 1.0)
        {
            throw invalid_argument("alpha fora do intervalo: " + item);
        }
        alphas.push_back(a);
    }
    if (alphas.empty())
    {
        throw invalid_argument("lista de alphas vazia");
    }
    return alphas;
}

// Junta os alphas com ';' para nao quebrar as colunas do CSV.
string alphasParaTexto(const vector<double> &alphas)
{
    ostringstream out;
    for (size_t i = 0; i < alphas.size(); i++)
    {
        if (i > 0)
            out << ";";
        out << alphas[i];
    }
    return out.str();
}

int main(int argc, char *argv[])
{

    // --passos (sempre o ultimo argumento): mostra o guloso passo a passo
    bool mostrarPassos = false;
    if (argc > 1 && string(argv[argc - 1]) == "--passos")
    {
        mostrarPassos = true;
        argc--; // esconde a flag do resto da leitura de argumentos
    }

    if (argc < 3)
    {
                cerr << "Uso: " << argv[0] << " <instancia> <guloso|rand|reativo> [alpha(s)] [iter] [bloco] [semente]\n"
             << "  rand:    alpha unico, ex.: 0.15\n"
             << "  reativo: lista separada por virgula, ex.: 0.05,0.15,0.30\n";
        return 1;
    }

    string arquivoInstancia = argv[1];
    string modo = argv[2];

    // randomizado >=30 iteracoes e reativo >=300 com blocos de 30 a 50
    string textoAlpha = (argc > 3) ? argv[3] : (modo == "reativo" ? "0.05,0.15,0.30" : "0.05");
    int iteracoes = (argc > 4) ? stoi(argv[4]) : (modo == "reativo" ? 300 : 30);
    int bloco = (argc > 5) ? stoi(argv[5]) : 30;

    vector<double> alphas;
    try
    {
        alphas = lerAlphas(textoAlpha);
    }
    catch (const exception &e)
    {
        cerr << "Parametro alpha invalido: " << e.what() << "\n";
        return 1;
    }
    if (modo == "rand" && alphas.size() != 1)
    {
        cerr << "o modo rand recebe um unico alpha\n";
        return 1;
    }
    if (iteracoes <= 0 || bloco <= 0)
    {
        cerr << "iter e bloco devem ser positivos\n";
        return 1;
    }

    if (modo == "reativo" && (bloco < 30 || bloco > 50))
    {
        cerr << "Aviso: o enunciado pede blocos de 30 a 50 iteracoes (recebido " << bloco << ")\n";
    }

    // gerador de semente: usa parametro da linha de comando ou timestamp
    unsigned int seed;
    if (argc > 6)
    {
        seed = static_cast<unsigned int>(stoul(argv[6]));
    }
    else
    {
        seed = static_cast<unsigned int>(chrono::system_clock::now().time_since_epoch().count());
    }
    cout << "Semente utilizada: " << seed << "\n";
    mt19937 rgn(seed);

    Grafo g = lerInstancia(arquivoInstancia);

    Solucao melhorSol;
    double media = 0.0;
    double alphaMelhor = -1.0;

    auto inicio = chrono::high_resolution_clock::now();

    if (modo == "guloso")
    {
        melhorSol = guloso(g, mostrarPassos);
        media = melhorSol.valor;
    }
    else if (modo == "rand")
    {
        ResultadoExecucao res = gulosoRandomizado(g, alphas[0], iteracoes, rgn);
        melhorSol = res.melhor;
        media = res.media;
        alphaMelhor = res.alphaMelhor;
    }
    else if (modo == "reativo")
    {
        ResultadoExecucao res = gulosoReativo(g, alphas, iteracoes, bloco, rgn);
        melhorSol = res.melhor;
        media = res.media;
        alphaMelhor = res.alphaMelhor;
    }
    else
    {
        cerr << "Modo desconhecido: " << modo << "\n";
        return 1;
    }

    auto fim = chrono::high_resolution_clock::now();
    chrono::duration<double> duracao = fim - inicio;

    // verificacao
    string erro;
    if (!verifica(g, melhorSol, erro))
    {
        cerr << "[Falha verificador] Solucao invalida: " << erro << "\n";
        return 2;
    }
    cout << "[Sucesso] Solucao verificada com sucesso! Folhas: " << melhorSol.valor << "\n";
    if (modo == "reativo")
    {
        cout << "Alpha da melhor solucao: " << alphaMelhor << "\n";
    }
    cout << "Arestas da arvore (formato csacademy):\n";
    imprimirCSAcademy(melhorSol);

    // impressao CSV
    // colunas
    // data, hora, instancia e outros parametros

    time_t agora = time(nullptr);
    char dataHora[20];
    strftime(dataHora, sizeof(dataHora), "%Y-%m-%d %H:%M:%S", localtime(&agora));

    bool arquivoNovo = !ifstream("resultados.csv").good();
    ofstream csv("resultados.csv", ios::app);
    if (arquivoNovo)
    {
        csv << "datahora,instancia,algoritmo,alphas,iteracoes,bloco,semente,tempo_s,"
            << "melhor_valor,media,alpha_melhor\n";
    }
    csv << dataHora << "," << arquivoInstancia << "," << modo << ","
        << (modo == "guloso" ? "" : alphasParaTexto(alphas)) << ","
        << (modo == "guloso" ? "" : to_string(iteracoes)) << ","
        << (modo == "reativo" ? to_string(bloco) : "") << ","
        << seed << "," << fixed << setprecision(4) << duracao.count() << ","
        << melhorSol.valor << "," << media << ",";
    if (modo != "guloso")
        csv << alphaMelhor;
    csv << "\n";
    return 0;
}
