#include "algoritmos.h"

Solucao guloso(const Grafo& g) {
    Solucao sol;
    // TODO: Implementar lógica de expansão de folhas com desempate pelo menor índice
    return sol;
}

ResultadoExecucao gulosoRandomizado(const Grafo& g, double alpha, int iteracoes, std::mt19937& rng) {
    ResultadoExecucao res;
    // TODO: Chamar o construtivo randomizado 'iteracoes' vezes com a semente rng
    return res;
}

ResultadoExecucao gulosoReativo(const Grafo& g, const std::vector<double>& alphas, 
                               int iteracoes, int bloco, std::mt19937& rng) {
    ResultadoExecucao res;
    // TODO: Implementar atualização das probabilidades a cada 'bloco' iterações
    return res;
}
