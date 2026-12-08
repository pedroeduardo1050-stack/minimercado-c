# MiniMercado - controle de estoque e caixa (C99)
Compilar e rodar:  gcc -Wall -Wextra -pedantic -std=c99 -o minimercado main.c && ./minimercado
Primeira execucao: use a opcao 6 (produtos de demonstracao).
Testes: cd testes && ./executar_testes.sh   (SAN=1 para AddressSanitizer/UBSan)
Fuzzer: python3 testes/fuzz.py ./minimercado 1000
Pastas: versoes_iniciais/ (v1 de cada modulo, com falhas), capturas/, docs/ (fluxograma).
Equipe: Pedro Eduardo Ferreira Carvalho (5179926), Deivid Rodrigues Santos (5183163), Heitor Felix de Freitas (5178046) e Raissa Ribeiro de Paiva (1231408).
