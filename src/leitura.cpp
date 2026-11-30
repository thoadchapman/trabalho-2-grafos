#include "leitura.h"
#include <fstream>
#include <stdexcept>

Grafo lerInstancia(const std::string& caminho) {
    std::ifstream arq(caminho);
    if (!arq.is_open()) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo: " + caminho);
    }
    
    // FORMATO PADRÃO TEMPORÁRIO: V e E na primeira linha, seguidos de pares u v
    int n, m;
    if (!(arq >> n >> m)) {
        throw std::runtime_error("Formato de arquivo invalido");
    }

    Grafo g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        arq >> u >> v;
        // Se a instância for 1-indexada, converta aqui para 0-indexada se necessário
        g.adicionarAresta(u, v);
    }
    
    g.finalizarCarregamento();
    return g;
}
