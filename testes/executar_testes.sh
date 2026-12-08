#!/bin/bash
# Compila o MiniMercado e roda a suite de testes (e, opcionalmente, o fuzzer).
# Uso: ./executar_testes.sh            (compilacao normal)
#      SAN=1 ./executar_testes.sh      (com AddressSanitizer + UBSan)
cd "$(dirname "$0")"
FLAGS="-Wall -Wextra -pedantic -std=c99"
if [ "$SAN" = "1" ]; then FLAGS="$FLAGS -g -fsanitize=address,undefined -fno-sanitize-recover=undefined"; fi
gcc $FLAGS -o ../minimercado ../main.c || exit 1
echo "Compilado sem avisos (flags: $FLAGS)"
python3 testes.py ../minimercado
