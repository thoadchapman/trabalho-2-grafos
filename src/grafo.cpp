#include "grafo.h"
#include <algorithm>

Grafo::Grafo(int n) : numVertices(n), numArestas(0), listaAdj(n) {}

void Grafo::adicionarAresta(int u, int v)
{
    if (u >= 0 && u < numVertices && v >= 0 && v < numVertices)
    {
        listaAdj[u].push_back(v);
        listaAdj[v].push_back(u);
        numArestas++;
    }
}

void Grafo::finalizarCarregamento()
{
    for (auto &vizinhos : listaAdj)
    {
        std::sort(vizinhos.begin(), vizinhos.end());
    }
}

int Grafo::n() const { return numVertices; }
int Grafo::m() const { return numArestas; }
const std::vector<int> &Grafo::adj(int v) const { return listaAdj[v]; }
int Grafo::grau(int v) const { return static_cast<int>(listaAdj[v].size()); }

bool Grafo::existeAresta(int u, int v) const
{
    if (u < 0 || u >= numVertices || v < 0 || v >= numVertices)
        return false;
    return std::binary_search(listaAdj[u].begin(), listaAdj[u].end(), v);
}

int Grafo::verticeMaiorGrau() const
{
    int vertice_maior_grau = 0;
    for (int i = 1; i < numVertices; i++)
    {
        if (this->grau(i) > this->grau(vertice_maior_grau))
        {
            vertice_maior_grau = i;
        }
    }
    return vertice_maior_grau;
}
