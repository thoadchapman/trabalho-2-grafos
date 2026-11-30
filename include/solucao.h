#ifndef SOLUCAO_H
#define SOLUCAO_H

#include <vector>
#include <utility>

// Representa uma solução de árvore geradora
struct Solucao {
    std::vector<std::pair<int, int>> arestas; // |V| - 1 arestas
    int valor = 0;                            // Número de folhas recalculado/obtido
};

// Estrutura para consolidar o relatório dos algoritmos estocásticos
struct ResultadoExecucao {
    Solucao melhor;
    double media = 0.0;
    double alphaMelhor = -1.0;
};

#endif // SOLUCAO_H
