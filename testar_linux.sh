#!/bin/bash
# Acceptance test for trabalho-2-grafos on a clean Linux Mint.
# Usage: bash testar_linux.sh [repo-url] [branch]
# Clones into a new temporary folder, so only what is really on GitHub is tested.
export LC_ALL=C
URL="${1:-https://github.com/thoadchapman/trabalho-2-grafos}"
DIR=$(mktemp -d) || exit 1
LOG="$PWD/relatorio_teste_$(date +%Y%m%d_%H%M%S).log"
exec > >(tee "$LOG") 2>&1
FAIL=0; WARN=0
ok()   { echo "[PASS] $1"; }
bad()  { echo "[FAIL] $1"; FAIL=$((FAIL+1)); }
warn() { echo "[WARN] $1"; WARN=$((WARN+1)); }
check(){ local name="$1"; shift; if "$@" > "$DIR/out.txt" 2>&1; then ok "$name"; else bad "$name"; tail -15 "$DIR/out.txt"; fi; }

echo "== Environment"
grep PRETTY_NAME /etc/os-release
for t in git g++ make python3; do
    command -v $t >/dev/null || { bad "$t missing (sudo apt install build-essential git python3)"; exit 1; }
done
g++ --version | head -1

echo "== Clone"
git clone -q ${2:+--branch "$2"} "$URL" "$DIR/repo" || { bad "git clone"; exit 1; }
cd "$DIR/repo" || exit 1
echo "branch $(git branch --show-current)"
git log -1 --format='commit %h %ad %s'

echo "== Files"
[ -f instrucoes_execucao.txt ] && ok "instructions .txt in the root" || bad "no instrucoes_execucao.txt"
[ -f Makefile ] && ok "Makefile (exact capitalization)" || bad "no Makefile"
[ -x rodar_experimentos.sh ] && ok "script is executable" || bad "rodar_experimentos.sh lacks +x"
CR=$(grep -lI $'\r' Makefile *.sh *.txt scripts/* src/* include/* tests/* 2>/dev/null)
[ -z "$CR" ] && ok "no Windows line endings" || bad "CRLF in: $CR"
# Linux is case sensitive: every local #include must match a file name exactly
MISS=0
for h in $(sed -n 's/^.*#include *"\([^"]*\)".*/\1/p' src/* include/* tests/*); do
    [ -f "include/$h" ] || { MISS=1; echo "  not found: $h"; }
done
[ $MISS = 0 ] && ok "#include names match" || bad "#include case or path"

echo "== Build and tests"
check "make" make
grep -i 'warning' "$DIR/out.txt" && warn "compiler warnings"
check "make teste (verifier)" make teste
check "make teste_alg (small instances)" make teste_alg
check "strict build (sanitizers + checked STL)" g++ -std=c++17 -g -D_GLIBCXX_DEBUG \
    -fsanitize=address,undefined -fno-sanitize-recover=all -Iinclude src/*.cpp -o "$DIR/strict"

echo "== Every algorithm on small, medium and large instances"
for i in instancias_pequenas/g1.txt instancias/Arasbaran_Real_Case/*.txt \
         instancias/Existing_Instances/V0030_d10.txt instancias/Existing_Instances/V0200_d70.txt; do
    check "guloso  $i" "$DIR/strict" "$i" guloso
    check "rand    $i" "$DIR/strict" "$i" rand 0.15 30
    check "reativo $i" "$DIR/strict" "$i" reativo 0.05,0.15,0.30 300 30
done
check "guloso --passos" ./arvore instancias_pequenas/g1.txt guloso --passos

echo "== Every instance loads and passes the verifier"
N=0; E=0
for i in instancias/*/*.txt instancias_pequenas/*.txt; do
    N=$((N+1)); timeout 120 ./arvore "$i" guloso >/dev/null 2>&1 || { E=$((E+1)); echo "  failed: $i"; }
done
[ $E = 0 ] && ok "$N instances" || bad "$E of $N instances"

echo "== Same seed, same tree"
I=instancias/Existing_Instances/V0100_d10.txt
./arvore $I rand 0.30 30 30 12345 > "$DIR/a"; ./arvore $I rand 0.30 30 30 12345 > "$DIR/b"
cmp -s "$DIR/a" "$DIR/b" && ok "reproducible" || bad "not reproducible"

echo "== Bad input should give a message, not a crash"
crash(){ local name="$1"; shift; "$@" >/dev/null 2>&1; local c=$?
         [ $c -lt 126 ] && ok "$name (exit $c)" || warn "$name crashed (exit $c)"; }
crash "missing file"     ./arvore nao_existe.txt guloso
crash "text as number"   ./arvore $I rand 0.15 abc
printf '4 2\n0 1\n2 3\n' > "$DIR/disc.txt"
crash "disconnected graph" ./arvore "$DIR/disc.txt" guloso

echo "== Consolidation script"
rm -f resultados.csv
for k in 1 2 3; do ./arvore $I rand 0.15 30 >/dev/null; done
check "consolidar.py" python3 scripts/consolidar.py

echo
echo "FAILURES: $FAIL   WARNINGS: $WARN"
echo "Log: $LOG"
echo "Clone kept in: $DIR/repo"
[ $FAIL = 0 ]
