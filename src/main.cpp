#include <iostream>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>
#include "grafo.h"
#include "leitura.h"
#include "verificador.h"
#include "algoritmos.h"

void imprimirCSAcademy(const Solucao& sol) {
    for (const auto& [u, v] : sol.arestas) {
        std::cout << u << " " << v << "\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Uso: " << argv[0] << " <instancia> <guloso|rand|reativo> [alpha] [iter] [bloco] [semente]\n";
        return 1;
    }

    std::string arquivoInstancia = argv[1];
    std::string modo = argv[2];

    double alpha = (argc > 3) ? std::stod(argv[3]) : 0.05;
    int iteracoes = (argc > 4) ? std::stoi(argv[4]) : 30;
    int bloco = (argc > 5) ? std::stoi(argv[5]) : 30;

    // Gerador de semente: usa parâmetro de linha de comando ou timestamp
    unsigned int seed;
    if (argc > 6) {
        seed = static_cast<unsigned int>(std::stoul(argv[6]));
    } else {
        seed = static_cast<unsigned int>(std::chrono::system_clock::now().time_since_epoch().count());
    }
    std::cout << "Semente utilizada: " << seed << "\n";
    std::mt19937 rng(seed);

    Grafo g = lerInstancia(arquivoInstancia);

    Solucao melhorSol;
    double media = 0.0;
    double alphaMelhor = -1.0;

    auto inicio = std::chrono::high_resolution_clock::now();

    if (modo == "guloso") {
        melhorSol = guloso(g);
        media = melhorSol.valor;
    } else if (modo == "rand") {
        ResultadoExecucao res = gulosoRandomizado(g, alpha, iteracoes, rng);
        melhorSol = res.melhor;
        media = res.media;
    } else if (modo == "reativo") {
        std::vector<double> alphas = {0.05, 0.15, 0.30};
        ResultadoExecucao res = gulosoReativo(g, alphas, iteracoes, bloco, rng);
        melhorSol = res.melhor;
        media = res.media;
        alphaMelhor = res.alphaMelhor;
    } else {
        std::cerr << "Modo desconhecido: " << modo << "\n";
        return 1;
    }

    auto fim = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duracao = fim - inicio;

    // Verificação de Corretude
    std::string erro;
    if (!verifica(g, melhorSol, erro)) {
        std::cerr << "[FALHA VERIFICADOR] Solucao invalida: " << erro << "\n";
        return 2;
    }
    std::cout << "[SUCESSO] Solucao verificada com sucesso! Folhas: " << melhorSol.valor << "\n";

    // Impressão CSV (compatível com a planilha)
    // Colunas: data/hora, instancia, algoritmo, alpha, iteracoes, bloco, semente, tempo_s, melhor_valor, media
    std::ofstream csv("resultados.csv", std::ios::app);
    csv << arquivoInstancia << "," << modo << "," << alpha << "," << iteracoes << "," 
        << bloco << "," << seed << "," << std::fixed << std::setprecision(4) 
        << duracao.count() << "," << melhorSol.valor << "," << media << "\n";

    return 0;
}
