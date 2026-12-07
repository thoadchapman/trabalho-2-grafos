#!/usr/bin/env python3
"""Consolida o resultados.csv para as tabelas do relatorio.

Para cada instancia, algoritmo e alpha(s), calcula:
  - o melhor valor entre as execucoes;
  - a media dos melhores valores das execucoes;
  - o tempo medio;
  - o desvio percentual do melhor e da media em relacao a BKS.

Uso: python3 scripts/consolidar.py [resultados.csv] [scripts/bks.csv] [consolidado.csv]
"""
import csv
import os
import sys
from collections import defaultdict
from statistics import mean


def ler_bks(caminho):
    """Le o arquivo instancia,bks. Instancias sem valor ficam de fora."""
    bks = {}
    if not os.path.exists(caminho):
        print(f"Aviso: {caminho} nao encontrado; os desvios ficam vazios")
        return bks
    with open(caminho, newline="") as f:
        for linha in csv.DictReader(f):
            if linha["bks"].strip():
                bks[linha["instancia"].strip()] = int(linha["bks"])
    return bks


def desvio(bks, valor):
    """Maximizacao: quanto falta, em %, para chegar na BKS."""
    if bks is None or bks == 0:
        return ""
    return f"{100.0 * (bks - valor) / bks:.2f}"


def main():
    arq_resultados = sys.argv[1] if len(sys.argv) > 1 else "resultados.csv"
    arq_bks = sys.argv[2] if len(sys.argv) > 2 else "scripts/bks.csv"
    arq_saida = sys.argv[3] if len(sys.argv) > 3 else "consolidado.csv"

    bks = ler_bks(arq_bks)

    # agrupa as execucoes por (instancia, algoritmo, alphas)
    grupos = defaultdict(list)
    with open(arq_resultados, newline="") as f:
        for linha in csv.DictReader(f):
            nome = os.path.splitext(os.path.basename(linha["instancia"]))[0]
            chave = (nome, linha["algoritmo"], linha["alphas"])
            grupos[chave].append((int(linha["melhor_valor"]), float(linha["tempo_s"])))

    with open(arq_saida, "w", newline="") as f:
        saida = csv.writer(f)
        saida.writerow(["instancia", "algoritmo", "alphas", "execucoes", "bks",
                        "melhor", "media_melhores", "tempo_medio_s",
                        "desvio_melhor_pct", "desvio_media_pct"])
        for (nome, algoritmo, alphas), execucoes in sorted(grupos.items()):
            valores = [v for v, _ in execucoes]
            tempos = [t for _, t in execucoes]
            melhor = max(valores)
            media = mean(valores)
            b = bks.get(nome)
            saida.writerow([nome, algoritmo, alphas, len(execucoes),
                            "" if b is None else b,
                            melhor, f"{media:.2f}", f"{mean(tempos):.4f}",
                            desvio(b, melhor), desvio(b, media)])
            if len(execucoes) != 10:
                print(f"Aviso: {nome} {algoritmo} {alphas} tem {len(execucoes)} execucoes (esperado 10)")

    print(f"Pronto: {len(grupos)} linhas em {arq_saida}")


if __name__ == "__main__":
    main()