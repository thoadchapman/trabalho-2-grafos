#include "leitura.h"
#include <fstream>
#include <stdexcept>
#include <sstream>

using namespace std;

// Le dois formatos:
//  1) Literatura (Mendeley):  "V: n" / "E: m" / cabecalho / "eK Vi Vj" (vertices de 1 a n)
//  2) Nossas instancias pequenas: "n m" e depois "u v" (vertices de 0 a n-1)

Grafo lerInstancia(const string &caminho)
{
    ifstream arq(caminho);
    if (!arq.is_open())
    {
        throw runtime_error("Nao foi possivel abrir o arquivo " + caminho);
    }

    string primeiro;
    arq >> primeiro;

    if (primeiro != "V:")
    {
        int n = stoi(primeiro);
        int m;
        arq >> m;
        Grafo g(n);
        for (int i = 0; i < m; i++)
        {
            int u, v;
            if (!(arq >> u >> v))
            {
                throw runtime_error("Arquivo terminou antes das " + to_string(m) + " arestas");
            }
            g.adicionarAresta(u, v);
        }
        g.finalizarCarregamento();
        return g;
    }

    // formato da literatura
    int n, m;
    string rotuloE;
    arq >> n >> rotuloE >> m;
    if (rotuloE != "E:")
    {
        throw runtime_error("Formato invalido, esperava E: na segunda linha");
    }

    string linha;
    getline(arq, linha);
    getline(arq, linha);

    Grafo g(n);
    for (int k = 1; k <= m; k++)
    {
        if (!getline(arq, linha))
        {
            throw runtime_error("Arquivo terminou antes das " + to_string(m) + " arestas");
        }
        string id = "e" + to_string(k);
        if (linha.compare(0, id.size(), id) != 0)
        {
            throw runtime_error("Linha da aresta " + id + " fora de ordem");
        }
        stringstream ss(linha.substr(id.size()));
        int u, v;
        if (!(ss >> u >> v) || u < 1 || u > n || v < 1 || v > n)
        {
            throw runtime_error("Aresta " + id + " invalida");
        }
        g.adicionarAresta(u - 1, v - 1); // arquivo comeca em 1, o grafo em 0
    }
    g.finalizarCarregamento();
    return g;
}
