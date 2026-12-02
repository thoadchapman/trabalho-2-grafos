#ifndef GRAFO_H
#define GRAFO_H

#include <vector>

// Grafo não direcionado, não ponderado (Interface somente-leitura após carregado)
class Grafo {
public:
    explicit Grafo(int n);

    void adicionarAresta(int u, int v);
    void finalizarCarregamento(); // Ordena listas para permitir busca binária

    int n() const;
    int m() const;
    const std::vector<int>& adj(int v) const;
    int grau(int v) const;
    bool existeAresta(int u, int v) const;
    int verticeMaiorGrau() const;
private:
    int numVertices;
    int numArestas;
    std::vector<std::vector<int>> listaAdj;
};

#endif // GRAFO_H
