#!/usr/bin/env python3
"""Gera as tabelas do relatorio (LaTeX) a partir do resultados.csv.

Para cada instancia e algoritmo (guloso, rand com cada alpha, reativo):
  - melhor valor das 10 execucoes e media dos melhores valores das execucoes;
  - desvio percentual em relacao a melhor solucao conhecida (BKS):
        desvio = 100 * (BKS - z) / BKS      (problema de maximizacao;
        positivo = pior que a literatura, negativo = melhor que a literatura);
  - tempo medio (em segundos).

Saidas:
  tabelas_resultados.tex   tabelas por instancia (subconjunto fixo) + medias das 96
  resumo_resultados.txt    estatisticas usadas no texto da secao de resultados
  consolidado_por_instancia.csv  todas as 96 instancias (valores, desvios e tempos)

Uso: python3 scripts/gerar_tabelas.py [resultados.csv] [scripts/bks.csv] [pasta_saida]
"""
import csv
import os
import sys
from collections import defaultdict
from statistics import mean

ALGS = [
    ("guloso", "guloso", ""),
    ("r005", "rand", "0.05"),
    ("r015", "rand", "0.15"),
    ("r030", "rand", "0.3"),
    ("reativo", "reativo", "0.05;0.15;0.3"),
]
NOMES = {"guloso": "Guloso", "r005": "0,05", "r015": "0,15", "r030": "0,30", "reativo": "Reativo"}

# Subconjunto exibido por instancia: uma instancia por numero de vertices, com a
# densidade percorrendo ciclicamente 10, 20, 30, 50, 70 e 5 (criterio fixado
# antes de olhar os resultados), mais a instancia real Arasbaran.
TAMANHOS = ["0030", "0050", "0070", "0100", "0120", "0150", "0200", "0300",
            "0400", "0500", "0600", "0700", "0800", "0900", "1000", "2000"]
DENSIDADES = ["10", "20", "30", "50", "70", "05"]
SUBCONJUNTO = [f"V{t}_d{DENSIDADES[i % 6]}" for i, t in enumerate(TAMANHOS)] + ["Arasbaran_Real_Case"]


def virg(x, casas=1):
    texto = f"{abs(x):.{casas}f}".replace(".", ",")
    return "$-$" + texto if x < 0 and float(f"{abs(x):.{casas}f}") != 0 else texto


def tex_nome(nome):
    return nome.replace("_", r"\_")


def ler_bks(caminho):
    bks = {}
    with open(caminho, newline="") as f:
        for linha in csv.DictReader(f):
            if linha["bks"].strip():
                bks[linha["instancia"].strip()] = int(linha["bks"])
    return bks


def ler_resultados(caminho):
    grupos = defaultdict(list)
    with open(caminho, newline="") as f:
        for linha in csv.DictReader(f):
            nome = os.path.splitext(os.path.basename(linha["instancia"]))[0]
            chave = (nome, linha["algoritmo"], linha["alphas"])
            grupos[chave].append((int(linha["melhor_valor"]), float(linha["tempo_s"])))
    return grupos


def desvio(bks, z):
    if bks is None:
        return None
    return 100.0 * (bks - z) / bks


def main():
    arq_res = sys.argv[1] if len(sys.argv) > 1 else "resultados.csv"
    arq_bks = sys.argv[2] if len(sys.argv) > 2 else "scripts/bks.csv"
    saida = sys.argv[3] if len(sys.argv) > 3 else "."
    bks = ler_bks(arq_bks)
    grupos = ler_resultados(arq_res)

    instancias = sorted({k[0] for k in grupos})
    dados = {}  # instancia -> alg -> dict
    avisos = []
    for inst in instancias:
        dados[inst] = {}
        for rotulo, algoritmo, alphas in ALGS:
            exec_ = grupos.get((inst, algoritmo, alphas))
            if not exec_:
                avisos.append(f"faltam dados: {inst} {rotulo}")
                continue
            if len(exec_) != 10:
                avisos.append(f"{inst} {rotulo}: {len(exec_)} execucoes (esperado 10)")
            vals = [v for v, _ in exec_]
            tempos = [t for _, t in exec_]
            b = bks.get(inst)
            dados[inst][rotulo] = {
                "melhor": max(vals), "media": mean(vals), "tempo": mean(tempos),
                "dev_melhor": desvio(b, max(vals)), "dev_media": desvio(b, mean(vals)),
            }

    # ---- CSV consolidado (todas as instancias) ----
    with open(os.path.join(saida, "consolidado_por_instancia.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["instancia", "bks", "algoritmo", "melhor", "media_melhores",
                    "desvio_melhor_pct", "desvio_media_pct", "tempo_medio_s"])
        for inst in instancias:
            for rotulo, _, _ in ALGS:
                d = dados[inst].get(rotulo)
                if not d:
                    continue
                b = bks.get(inst, "")
                w.writerow([inst, b, rotulo, d["melhor"], f"{d['media']:.2f}",
                            "" if d["dev_melhor"] is None else f"{d['dev_melhor']:.2f}",
                            "" if d["dev_media"] is None else f"{d['dev_media']:.2f}",
                            f"{d['tempo']:.4f}"])

    rotulos = [r for r, _, _ in ALGS]
    sub = [i for i in SUBCONJUNTO if i in dados]

    def negrito(texto, destaque):
        return rf"\textbf{{{texto}}}" if destaque else texto

    def cabecalho(com_lit, colunas_extra=""):
        c = r"\textbf{Instância} & " + (r"\textbf{Literatura} & " if com_lit else "")
        c += r"\textbf{Guloso} & \multicolumn{3}{c|}{\textbf{Randomizado}} & \textbf{Reativo} \\ "
        c += rf"\cline{{{3 if com_lit else 2}-{5 if com_lit else 4}}}" + "\n"
        c += (" & " + (" & " if com_lit else "")) + r" & {\bf 0,05} & {\bf 0,15} & {\bf 0,30} & \\" + "\n\\hline\n"
        return c

    def tabela(titulo, rotulo_tab, colunas, linhas, rodape=None):
        s = "\\begin{table}[htbp]\n\\centering\n"
        s += f"\\caption{{{titulo}}}\n\\renewcommand{{\\arraystretch}}{{1.0}}\n{{\n\\footnotesize\n\\setlength{{\\tabcolsep}}{{3pt}}\n"
        s += "\\begin{tabular}{|" + colunas + "|}\n\\hline\n" + linhas + "\\end{tabular}\n}\n"
        if rodape:
            s += "\\par\\vspace{2pt}{\\scriptsize " + rodape + "}\n"
        s += f"\\label{{{rotulo_tab}}}\n\\end{{table}}\n"
        return s

    saidas = []

    # ---- Tabela de valores originais: "melhor (media)" ----
    linhas = (r"\textbf{Instância} & \textbf{Literatura} & \textbf{Guloso} & \multicolumn{3}{c|}{\textbf{Randomizado}} & \textbf{Reativo} \\ \cline{4-6}" "\n"
              r" & & & {\bf 0,05} & {\bf 0,15} & {\bf 0,30} & \\" "\n\\hline\n")
    for inst in sub:
        d = dados[inst]
        melhor_linha = max(d[r]["melhor"] for r in rotulos)
        b = bks.get(inst)
        cel = []
        for r in rotulos:
            texto = f"{d[r]['melhor']} ({virg(d[r]['media'])})"
            diferem = len({d[x]["melhor"] for x in rotulos}) > 1
            cel.append(negrito(texto, diferem and d[r]["melhor"] == melhor_linha))
        linhas += f"{tex_nome(inst)} & {b if b is not None else '--'} & " + " & ".join(cel) + " \\\\\n"
    linhas += "\\hline\n"
    saidas.append(tabela(
        "Valores obtidos (número de folhas): melhor solução das 10 execuções e, entre parênteses, "
        "média das melhores soluções das 10 execuções",
        "tabValores", "l|c|c|c|c|c|c", linhas,
        r"Literatura: melhor solução conhecida (BKS). Em negrito, o maior valor da melhor solução em cada instância."))

    # ---- Tabelas de desvio (melhor e media) ----
    def linhas_desvio(chave):
        txt = (r"\textbf{Instância} & \textbf{BKS} & \textbf{Guloso} & \multicolumn{3}{c|}{\textbf{Randomizado}} & \textbf{Reativo} \\ \cline{4-6}" "\n"
               r" & & & {\bf 0,05} & {\bf 0,15} & {\bf 0,30} & \\" "\n\\hline\n")
        for inst in sub:
            d = dados[inst]
            b = bks.get(inst)
            if b is None:
                continue  # sem BKS: nao ha desvio a calcular
            vals = [d[r][chave] for r in rotulos]
            menor = min(round(x, 2) for x in vals)
            diferem = len({round(x, 2) for x in vals}) > 1
            cel = [negrito(virg(x, 2), diferem and round(x, 2) == menor) for x in vals]
            txt += f"{tex_nome(inst)} & {b} & " + " & ".join(cel) + " \\\\\n"
        txt += "\\hline\n"

        def media_linha(nome, conj):
            conj = [i for i in conj if i in bks and i in dados]
            if not conj:
                return ""
            vals = [mean(dados[i][r][chave] for i in conj) for r in rotulos]
            menor = min(round(x, 2) for x in vals)
            cel = [negrito(virg(x, 2), round(x, 2) == menor) for x in vals]
            return rf"\textbf{{{nome} ({len(conj)})}} & & " + " & ".join(cel) + " \\\\\n"

        txt += media_linha("Média exibidas", sub)
        txt += media_linha("Média todas", instancias)
        txt += "\\hline\n"
        return txt

    rodape_dev = (r"Desvio $= 100\,(\mathrm{BKS} - z)/\mathrm{BKS}$: positivo indica solução pior que a BKS, "
                  r"negativo indica solução melhor. Arasbaran não tem BKS na literatura usada. "
                  r"Entre parênteses, o número de instâncias com BKS em cada média.")
    saidas.append(tabela(
        "Desvio percentual (\\%) da melhor solução das 10 execuções em relação à melhor solução conhecida",
        "tabResultMelhor", "l|c|c|c|c|c|c", linhas_desvio("dev_melhor"), rodape_dev))
    saidas.append(tabela(
        "Desvio percentual (\\%) da média das melhores soluções das 10 execuções em relação à melhor solução conhecida",
        "tabResultMedia", "l|c|c|c|c|c|c", linhas_desvio("dev_media"), rodape_dev))

    # ---- Tabela de tempo (segundos) ----
    def fmt_t(x):
        return r"$<$\,0,0001" if x < 0.00005 else virg(x, 4)

    txt = (r"\textbf{Instância} & \textbf{Guloso} & \multicolumn{3}{c|}{\textbf{Randomizado}} & \textbf{Reativo} \\ \cline{3-5}" "\n"
           r" & & {\bf 0,05} & {\bf 0,15} & {\bf 0,30} & \\" "\n\\hline\n")
    for inst in sub:
        d = dados[inst]
        txt += f"{tex_nome(inst)} & " + " & ".join(fmt_t(d[r]["tempo"]) for r in rotulos) + " \\\\\n"
    txt += "\\hline\n"
    txt += r"\textbf{Média exibidas (" + str(len(sub)) + ")} & " + " & ".join(
        fmt_t(mean(dados[i][r]["tempo"] for i in sub)) for r in rotulos) + " \\\\\n"
    txt += r"\textbf{Média todas (" + str(len(instancias)) + ")} & " + " & ".join(
        fmt_t(mean(dados[i][r]["tempo"] for i in instancias)) for r in rotulos) + " \\\\\n\\hline\n"
    saidas.append(tabela("Tempo médio de execução de cada algoritmo, em segundos",
                         "tabResultTempo", "l|c|c|c|c|c", txt,
                         r"$<$\,0,0001: média abaixo da resolução do cronômetro registrada no arquivo de resultados."))

    with open(os.path.join(saida, "tabelas_resultados.tex"), "w", encoding="utf-8") as f:
        f.write("\n".join(saidas))

    # ---- Resumo para o texto ----
    com_bks = [i for i in instancias if i in bks]
    pequenas = [i for i in com_bks if i.startswith("V") and int(i[1:5]) <= 200]
    grandes = [i for i in com_bks if i.startswith("V") and int(i[1:5]) >= 300]
    res = []
    res.append(f"instancias com resultados: {len(instancias)}; com BKS: {len(com_bks)}")
    for av in avisos:
        res.append("AVISO: " + av)
    for chave, nome in (("dev_melhor", "MELHOR"), ("dev_media", "MEDIA")):
        res.append(f"\n== desvio {nome} vs BKS (media; positivo = pior) ==")
        for rot_conj, conj in (("todas", com_bks), ("30-200", pequenas), ("300-2000", grandes)):
            if not conj:
                continue
            linha = ", ".join(f"{r}={mean(dados[i][r][chave] for i in conj):.3f}" for r in rotulos)
            res.append(f"{rot_conj} ({len(conj)}): {linha}")
        res.append("por tamanho:")
        for t in TAMANHOS:
            conj = [i for i in com_bks if i.startswith(f"V{t}_")]
            if conj:
                res.append(f"  V{t} ({len(conj)}): " + ", ".join(
                    f"{r}={mean(dados[i][r][chave] for i in conj):.2f}" for r in rotulos))
    res.append("\n== contagem de instancias (melhor solucao vs BKS) ==")
    for r in rotulos:
        iguais = sum(1 for i in com_bks if round(dados[i][r]["dev_melhor"], 9) == 0)
        melhores = sum(1 for i in com_bks if dados[i][r]["dev_melhor"] < -1e-9)
        piores = sum(1 for i in com_bks if dados[i][r]["dev_melhor"] > 1e-9)
        res.append(f"{r}: melhor que BKS={melhores}, igual={iguais}, pior={piores}")
    res.append("\n== instancias onde o reativo fica pior que a BKS (melhor) ==")
    for i in com_bks:
        if dados[i]["reativo"]["dev_melhor"] > 1e-9:
            res.append(f"  {i}: bks={bks[i]} reativo={dados[i]['reativo']['melhor']}")
    res.append("\n== melhor entre os algoritmos (empates contam para todos) ==")
    for chave, nome in (("melhor", "melhor solucao"), ("media", "media das 10")):
        cont = {r: 0 for r in rotulos}
        for i in instancias:
            m = max(round(dados[i][r][chave], 9) for r in rotulos)
            for r in rotulos:
                if round(dados[i][r][chave], 9) == m:
                    cont[r] += 1
        res.append(f"{nome}: " + ", ".join(f"{r}={cont[r]}" for r in rotulos) + f" de {len(instancias)}")
    res.append("\n== tempo medio (s) por tamanho ==")
    for t in TAMANHOS:
        conj = [i for i in instancias if i.startswith(f"V{t}_")]
        if conj:
            res.append(f"  V{t}: " + ", ".join(f"{r}={mean(dados[i][r]['tempo'] for i in conj):.4f}" for r in rotulos))
    arq = [i for i in instancias if i.startswith("Arasbaran")]
    if arq:
        res.append("  Arasbaran: " + ", ".join(f"{r}={dados[arq[0]][r]['tempo']:.4f}" for r in rotulos))
    res.append("\n== tempo medio (s) todas ==")
    res.append(", ".join(f"{r}={mean(dados[i][r]['tempo'] for i in instancias):.4f}" for r in rotulos))
    with open(os.path.join(saida, "resumo_resultados.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(res) + "\n")
    print("\n".join(res[:3]))
    print(f"Pronto: {saida}/tabelas_resultados.tex, resumo_resultados.txt, consolidado_por_instancia.csv")


if __name__ == "__main__":
    main()
