#include <iostream>
#include <string>
#include "grafo.h"
#include "solucao.h"
#include "verificador.h"

using namespace std;

// Grafo de teste com 4 vertices: um quadrado 0-1-2-3 com a diagonal 0-2.
//
//   0 --- 1
//   | \   |
//   |  \  |
//   3 --- 2

Grafo montarGrafoTeste()
{
    Grafo g(4);
    g.adicionarAresta(0, 1);
    g.adicionarAresta(1, 2);
    g.adicionarAresta(2, 3);
    g.adicionarAresta(3, 0);
    g.adicionarAresta(0, 2);
    g.finalizarCarregamento();
    return g;
}

Solucao criarSolucao(const vector<pair<int, int>> &arestas, int valor)
{
    Solucao s;
    s.arestas = arestas;
    s.valor = valor;
    return s;
}

// Roda um caso e compara a resposta do verificador com a esperada.
// Retorna true se o verificador respondeu o que era esperado.
bool rodarCaso(const string &nome, const Grafo &g, const Solucao &s, bool esperado)
{
    string erro;
    bool resultado = verifica(g, s, erro);
    bool passou = (resultado == esperado);

    cout << (passou ? "[OK]     " : "[FALHOU] ") << nome;
    if (!resultado)
        cout << "  -> motivo: " << erro;
    cout << "\n";
    return passou;
}

int main()
{
    Grafo g = montarGrafoTeste();
    int falhas = 0;

    // 1. Estrela a partir do 0: arvore valida com 3 folhas (1, 2 e 3)
    if (!rodarCaso("arvore valida (estrela no 0)", g,
                   criarSolucao({{0, 1}, {0, 2}, {0, 3}}, 3), true))
        falhas++;

    // 2. Caminho 1-0-3-2: arvore valida com 2 folhas (1 e 2)
    if (!rodarCaso("arvore valida (caminho)", g,
                   criarSolucao({{1, 0}, {0, 3}, {3, 2}}, 2), true))
        falhas++;

    // 3. Usa a aresta 1-3, que nao existe no grafo
    if (!rodarCaso("aresta inexistente (1-3)", g,
                   criarSolucao({{0, 1}, {1, 3}, {0, 2}}, 2), false))
        falhas++;

    // 4. Tem |V|-1 arestas, mas forma o ciclo 0-1-2 e deixa o 3 de fora
    if (!rodarCaso("ciclo / desconexa (3 isolado)", g,
                   criarSolucao({{0, 1}, {1, 2}, {2, 0}}, 0), false))
        falhas++;

    // 5. Faltando aresta: so 2 arestas para 4 vertices
    if (!rodarCaso("numero de arestas errado", g,
                   criarSolucao({{0, 1}, {0, 2}}, 2), false))
        falhas++;

    // 6. Arvore certa, mas o valor informado (2) nao bate com as 3 folhas reais
    if (!rodarCaso("valor da funcao objetivo errado", g,
                   criarSolucao({{0, 1}, {0, 2}, {0, 3}}, 2), false))
        falhas++;

    // 7. Vertice 9 nao existe no grafo
    if (!rodarCaso("vertice fora do grafo (9)", g,
                   criarSolucao({{0, 1}, {0, 2}, {0, 9}}, 3), false))
        falhas++;

    cout << "\n"
         << (7 - falhas) << " de 7 casos passaram\n";
    return (falhas == 0) ? 0 : 1;
}