#!/bin/bash
# Roda todos os experimentos do trabalho e grava tudo em resultados.csv
#   guloso:  10 execucoes (e deterministico; as 10 servem para o tempo medio)
#   rand:    3 alphas x 10 execucoes x 30 iteracoes
#   reativo: 10 execucoes x 300 iteracoes, blocos de 30, alphas 0.05,0.15,0.30
# Uso: ./rodar_experimentos.sh

if [ -f resultados.csv ]; then
    echo "Ja existe um resultados.csv. Renomeie ou apague antes, para nao misturar execucoes."
    exit 1
fi

make || exit 1

ALPHAS="0.05 0.15 0.30"
EXECUCOES=10

for inst in instancias/*/*.txt; do
    echo "== $inst"

    for i in $(seq 1 $EXECUCOES); do
        ./arvore "$inst" guloso > /dev/null
    done

    for a in $ALPHAS; do
        for i in $(seq 1 $EXECUCOES); do
            ./arvore "$inst" rand "$a" 30 > /dev/null
        done
    done

    for i in $(seq 1 $EXECUCOES); do
        ./arvore "$inst" reativo 0.05,0.15,0.30 300 30 > /dev/null
    done
done

echo "Pronto. Resultados em resultados.csv"