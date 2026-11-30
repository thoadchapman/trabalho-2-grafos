#include "verificador.h"
#include <queue>
#include <vector>

bool verifica(const Grafo& g, const Solucao& sol, std::string& motivoErro) {
    int n = g.n();
    
    // 1. Invariante de Arestas (|E| = |V| - 1)
    if (static_cast<int>(sol.arestas.size()) != n - 1) {
        motivoErro = "Numero de arestas incorreto: esperado " + std::to_string(n - 1) + 
                     ", obtido " + std::to_string(sol.arestas.size());
        return false;
    }

    std::vector<std::vector<int>> adjT(n);
    std::vector<int> grauT(n, 0);

    // 2. Invariante de Subgrafo (todas arestas de T devem existir em G)
    for (const auto& [u, v] : sol.arestas) {
        if (!g.existeAresta(u, v)) {
            motivoErro = "Aresta (" + std::to_string(u) + "," + std::to_string(v) + ") nao existe no grafo original";
            return false;
        }
        adjT[u].push_back(v);
        adjT[v].push_back(u);
        grauT[u]++;
        grauT[v]++;
    }

    // 3. Invariante de Conectividade (BFS em T)
    std::vector<bool> visitado(n, false);
    std::queue<int> fila;
    fila.push(0);
    visitado[0] = true;
    int visitadosCount = 1;

    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int v : adjT[u]) {
            if (!visitado[v]) {
                visitado[v] = true;
                visitadosCount++;
                fila.push(v);
            }
        }
    }

    if (visitadosCount != n) {
        motivoErro = "Grafo desconexo: apenas " + std::to_string(visitadosCount) + " vertices alcancados";
        return false;
    }

    // 4. Recálculo Independente da Função Objetivo (Folhas: grau == 1)
    int folhasContadas = 0;
    for (int i = 0; i < n; ++i) {
        if (grauT[i] == 1) folhasContadas++;
    }

    if (folhasContadas != sol.valor) {
        motivoErro = "Divergencia na funcao objetivo: alegado " + std::to_string(sol.valor) + 
                     ", recalculado " + std::to_string(folhasContadas);
        return false;
    }

    return true;
}
