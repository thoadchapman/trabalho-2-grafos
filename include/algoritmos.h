#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "grafo.h"
#include "solucao.h"
#include <vector>
#include <random>

// 1. Guloso Puro
// Escolhe sempre a folha da árvore com maior k (vizinhos fora). Desempate: menor índice.
Solucao guloso(const Grafo &g, bool mostrarPassos = false);

// 2. Guloso Randomizado (com LRC baseada em alpha)
ResultadoExecucao gulosoRandomizado(const Grafo &g, double alpha, int iteracoes, std::mt19937 &rng);

// 3. Guloso Randomizado Reativo (com blocos de probabilidades)
ResultadoExecucao gulosoReativo(const Grafo &g, const std::vector<double> &alphas,
                                int iteracoes, int bloco, std::mt19937 &rng);

#endif // ALGORITMOS_H
