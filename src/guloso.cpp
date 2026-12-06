#include "algoritmos.h"
#include <stdexcept>
#include <cmath>
#include <iostream>

int desempataLCR(const std::vector<int> &lcr_idx, const std::vector<int> &candidatos)
{
    int melhor_posicao_lcr = 0;
    int menor_id_vertice = candidatos[lcr_idx[0]];

    for (size_t i = 1; i < lcr_idx.size(); i++)
    {
        int id_vertice = candidatos[lcr_idx[i]];
        if (id_vertice < menor_id_vertice)
        {
            menor_id_vertice = id_vertice;
            melhor_posicao_lcr = static_cast<int>(i);
        }
    }
    return melhor_posicao_lcr;
}
int grauNaoDominado(const std::vector<int> &vizinhos, const std::vector<bool> &na_arvore)
{
    int grau = 0;
    for (int vizinho : vizinhos)
    {
        if (!na_arvore[vizinho])
        {
            grau++;
        }
    }
    return grau;
}
int desempata(const std::vector<int> &lcr, const Grafo &g, const std::vector<bool> &na_arvore)
{
    int idx_escolhido = 0;
    int maior_grau = grauNaoDominado(g.adj(lcr[idx_escolhido]), na_arvore);

    for (size_t i = 1; i < lcr.size(); i++)
    {
        int candidato = lcr[i];
        int grau_atual = grauNaoDominado(g.adj(candidato), na_arvore);

        if ((grau_atual > maior_grau) || ((grau_atual == maior_grau) && (candidato < lcr[idx_escolhido])))
        {
            idx_escolhido = static_cast<int>(i);
            maior_grau = grau_atual;
        }
    }
    return idx_escolhido;
}
void conectarVertice(const int pai, const int filho, std::vector<bool> &na_arvore, std::vector<int> &candidatos, std::vector<std::pair<int, int>> &arestas)
{
    na_arvore[filho] = true;
    candidatos.push_back(filho);
    arestas.push_back({pai, filho});
}
void removerCandidato(int idx_escolhido, std::vector<int> &candidatos)
{
    candidatos[idx_escolhido] = candidatos.back();
    candidatos.pop_back();
}
int contarFolhas(int numVertices, const std::vector<std::pair<int, int>> &arestas)
{
    std::vector<int> graus(numVertices, 0);
    for (const auto &[u, v] : arestas)
    {
        graus[u]++;
        graus[v]++;
    }
    int total_folhas = 0;
    for (int g : graus)
    {
        if (g == 1)
            total_folhas++;
    }
    return total_folhas;
};
inline double calcularLimiar(int kmax, int kmin, double alpha)
{
    return kmax - (alpha * (kmax - kmin));
}
std::vector<int> criarLCR(const std::vector<int> &candidatos, double limiar, const Grafo &g, const std::vector<bool> &na_arvore)
{
    // ATENCAO: essa funcao retorna um vetor com o INDICE dos valores na lista candidatos, NAO OS CANDIDATOS EM SI
    // a razao por tras disso eh facilitar a remocao do elemento escolhido da lista de candidatos
    std::vector<int> lcr_idx;
    for (size_t i = 0; i < candidatos.size(); i++)
    {
        int grau_atual = grauNaoDominado(g.adj(candidatos[i]), na_arvore);
        if (grau_atual >= limiar)
            lcr_idx.push_back(static_cast<int>(i));
    }
    return lcr_idx;
}
int aleatorio(size_t s, std::mt19937 &rng)
{
    std::uniform_int_distribution<size_t> dist(0, s);
    return dist(rng);
}
int selecionarMelhorCandidato(const std::vector<int> &candidatos, const Grafo &g, const std::vector<bool> &na_arvore, double alpha, std::mt19937 &rng)
{
    int kmax = -1;
    int kmin = 1e9;

    for (int c : candidatos)
    {
        int k = grauNaoDominado(g.adj(c), na_arvore);
        if (k > kmax)
            kmax = k;
        if (k < kmin)
            kmin = k;
    }
    double limiar = calcularLimiar(kmax, kmin, alpha);
    auto lcr_idx = criarLCR(candidatos, limiar, g, na_arvore);
    int sorteado;
    if (alpha == 0)
        sorteado = desempataLCR(lcr_idx, candidatos);
    else
        sorteado = aleatorio((lcr_idx.size() - 1), rng);
    return lcr_idx[sorteado];
}

void imprimirCandidatos(int passo, const std::vector<int> &candidatos, const Grafo &g, const std::vector<bool> &na_arvore)
{
    std::cout << "Passo " << passo << " - candidatos (vertice:k):";
    for (int c : candidatos)
    {
        std::cout << " " << c << ":" << grauNaoDominado(g.adj(c), na_arvore);
    }
    std::cout << "\n";
}

Solucao construtivo(const Grafo &g, double alpha, std::mt19937 &rng, bool mostrarPassos = false)
{
    Solucao sol;
    size_t max_arestas = static_cast<size_t>(g.n() - 1);
    sol.arestas.reserve(max_arestas);
    std::vector<bool> na_arvore(g.n(), false);
    std::vector<int> candidatos;

    int raiz = g.verticeMaiorGrau();

    na_arvore[raiz] = true;
    if (mostrarPassos)
        std::cout << "Raiz: " << raiz << " (grau " << g.grau(raiz) << ") -> arestas:";
    for (int vizinho : g.adj(raiz))
    {
        conectarVertice(raiz, vizinho, na_arvore, candidatos, sol.arestas);
        if (mostrarPassos)
            std::cout << " " << raiz << "-" << vizinho;
    }
    if (mostrarPassos)
        std::cout << "\n";

    int passo = 1;
    while (sol.arestas.size() < max_arestas)
    {
        if (candidatos.empty())
        {
            throw std::runtime_error("grafo desconexo: nao existe arvore geradora");
        }
        if (mostrarPassos)
            imprimirCandidatos(passo, candidatos, g, na_arvore);

        int idx_escolhido = selecionarMelhorCandidato(candidatos, g, na_arvore, alpha, rng);
        int vertice_atual = candidatos[idx_escolhido];
        removerCandidato(idx_escolhido, candidatos);

        if (mostrarPassos)
            std::cout << "  escolhido: " << vertice_atual << " -> arestas:";
        for (int v : g.adj(vertice_atual))
        {
            if (!na_arvore[v])
            {
                conectarVertice(vertice_atual, v, na_arvore, candidatos, sol.arestas);
                if (mostrarPassos)
                    std::cout << " " << vertice_atual << "-" << v;
            }
        }
        if (mostrarPassos)
            std::cout << "\n";
        passo++;
    }
    sol.valor = contarFolhas(g.n(), sol.arestas);
    if (mostrarPassos)
        std::cout << "Arvore completa com " << sol.arestas.size() << " arestas e " << sol.valor << " folhas\n";
    return sol;
}

Solucao guloso(const Grafo &g, bool mostrarPassos)
{
    std::mt19937 rng_dummy(0);
    return construtivo(g, 0.0, rng_dummy, mostrarPassos);
}
ResultadoExecucao gulosoRandomizado(const Grafo &g, double alpha, int iteracoes, std::mt19937 &rng)
{
    ResultadoExecucao res;
    res.alphaMelhor = alpha;
    for (int i = 0; i < iteracoes; i++)
    {
        Solucao solucao_atual = construtivo(g, alpha, rng);
        if (i == 0)
            res.melhor = solucao_atual;
        else if (solucao_atual.valor > res.melhor.valor)
            res.melhor = solucao_atual;
        res.media += solucao_atual.valor;
    }
    if (iteracoes > 0)
        res.media /= iteracoes;
    return res;
}
void atualizarPesos(int size, int delta, double melhor_valor, std::discrete_distribution<> &dist, const std::vector<double> &soma_valores, const std::vector<int> &contadores, std::vector<double> &pesos)
{
    double soma_q = 0.0;
    for (int l = 0; l < size; l++)
    {
        if (contadores[l] == 0)
            pesos[l] = 1.0;
        else
        {
            double media_atual = soma_valores[l] / static_cast<double>(contadores[l]);
            pesos[l] = std::pow((media_atual / melhor_valor), delta);
        }
        soma_q += pesos[l];
    }
    for (int l = 0; l < size; l++)
    {
        pesos[l] /= soma_q;
    }
    dist.param(std::discrete_distribution<>::param_type(pesos.begin(), pesos.end()));
}
ResultadoExecucao gulosoReativo(const Grafo &g, const std::vector<double> &alphas,
                                int iteracoes, int bloco, std::mt19937 &rng)
{
    int delta = 2;
    ResultadoExecucao res;
    res.media = 0.0;
    std::vector<double> soma_valores(alphas.size(), 0.0);
    std::vector<int> cont_alpha(alphas.size(), 0);
    std::vector<double> pesos(alphas.size(), 1.0);
    std::discrete_distribution<> dist(pesos.begin(), pesos.end());
    for (int i = 0; i < iteracoes; i++)
    {
        int k = dist(rng);
        Solucao sol = construtivo(g, alphas[k], rng);
        soma_valores[k] += sol.valor;
        cont_alpha[k]++;
        res.media += sol.valor;
        if ((i == 0) || (sol.valor > res.melhor.valor))
        {
            res.melhor = sol;
            res.alphaMelhor = alphas[k];
        }
        if ((i + 1) % bloco == 0)
            atualizarPesos(alphas.size(), delta, res.melhor.valor, dist, soma_valores, cont_alpha, pesos);
    }
    if (iteracoes > 0)
        res.media /= iteracoes;
    return res;
}
