#!/bin/bash
# Roda todos os experimentos do trabalho e grava tudo em resultados.csv
#   rand:    3 alphas x 10 execucoes x 30 iteracoes
#   reativo: 10 execucoes x 300 iteracoes, blocos de 30, alphas 0.05,0.15,0.30
#   guloso:  1 execucao (e deterministico)
# Uso: ./rodar_experimentos.sh

make || exit 1

ALPHAS="0.05 0.15 0.30"
EXECUCOES=10

for inst in instancias/*/*.txt; do
    echo "== $inst"

    ./arvore "$inst" guloso > /dev/null

    for a in $ALPHAS; do
        for i in $(seq 1 $EXECUCOES); do
            ./arvore "$inst" rand "$a" 30 30 > /dev/null
        done
    done

    for i in $(seq 1 $EXECUCOES); do
        ./arvore "$inst" reativo 0.05,0.15,0.30 300 30 > /dev/null
    done
done

echo "Pronto. Resultados em resultados.csv"
