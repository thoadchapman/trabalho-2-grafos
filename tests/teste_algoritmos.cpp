#include <iostream>
#include <string>
#include <vector>
#include <random>
#include "grafo.h"
#include "leitura.h"
#include "solucao.h"
#include "verificador.h"
#include "algoritmos.h"

using namespace std;

// Instancia pequena e o otimo (maximo de folhas) calculado a mao
struct CasoTeste
{
    string arquivo;
    int otimo;
};

// Confere uma solucao: tem que passar no verificador e ter o numero otimo de folhas.
// Retorna true se passou.
bool conferir(const string &nome, const Grafo &g, const Solucao &s, int otimo)
{
    string erro;
    bool valida = verifica(g, s, erro);
    bool passou = valida && (s.valor == otimo);

    cout << (passou ? "[OK]     " : "[FALHOU] ") << nome << ": "
         << s.valor << " folhas (otimo " << otimo << ")";
    if (!valida)
        cout << "  -> solucao invalida: " << erro;
    cout << "\n";
    return passou;
}

int main()
{
    vector<CasoTeste> casos = {
        {"instancias_pequenas/g1.txt", 4},
        {"instancias_pequenas/g2_ciclo.txt", 2},
        {"instancias_pequenas/g3_roda.txt", 5},
        {"instancias_pequenas/g4_haltere.txt", 6},
    };

    // semente fixa para o teste dar sempre o mesmo resultado
    mt19937 rng(12345);
    int total = 0;
    int falhas = 0;

    for (const CasoTeste &c : casos)
    {
        Grafo g = lerInstancia(c.arquivo);
        cout << c.arquivo << "\n";

        if (!conferir("  guloso ", g, guloso(g), c.otimo))
            falhas++;
        if (!conferir("  rand   ", g, gulosoRandomizado(g, 0.15, 30, rng).melhor, c.otimo))
            falhas++;
        if (!conferir("  reativo", g, gulosoReativo(g, {0.05, 0.15, 0.30}, 300, 30, rng).melhor, c.otimo))
            falhas++;
        total += 3;
    }

    cout << "\n"
         << (total - falhas) << " de " << total << " casos passaram\n";
    return (falhas == 0) ? 0 : 1;
}