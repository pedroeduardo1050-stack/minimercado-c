# -*- coding: utf-8 -*-
"""Fuzzer: gera sessoes aleatorias (validas e hostis) e confere que o programa nao trava,
nao aborta e nunca mostra valores absurdos. Uso: python3 fuzz.py ../minimercado [sessoes] [semente]"""
import random, re, subprocess, sys

BIN = sys.argv[1] if len(sys.argv) > 1 else "../minimercado"
N = int(sys.argv[2]) if len(sys.argv) > 2 else 1000
random.seed(int(sys.argv[3]) if len(sys.argv) > 3 else 12345)
LIXO = ["", " ", "abc", "-1", "0", "1", "2", "3", "4", "5", "6", "9999", "10000", "99999999999",
        "12,50", "12.5", "1.234", "A", "R", "V", "F", "C", "X", "S", "N", "s", "n", "x", "13", "sair",
        "101", "102", "103", "104", "105", "106", "999", "@#$%", "A"*70, "9"*30, "Arroz Integral",
        "15,03", "100", "300", "0,01", "\t", "  S  ", "-0", "1,", ",5", "1,2,3"]
PROIBIDOS = [r"\bnan\b", r"\binf\b", r"R\$ -", r"stack smashing", r"Segmentation", r"runtime error",
             r"AddressSanitizer", r"Floating point", r"-\d+ un"]
falhas = 0
for i in range(N):
    linhas = ["6"] if random.random() < 0.7 else []
    for _ in range(random.randint(5, 120)):
        linhas.append(random.choice(LIXO))
    entrada = "\n".join(linhas) + "\n"
    try:
        p = subprocess.run([BIN], input=entrada.encode(), capture_output=True, timeout=5)
    except subprocess.TimeoutExpired:
        print("TRAVOU (timeout) na sessao", i); falhas += 1; continue
    saida = (p.stdout + p.stderr).decode("utf-8", "replace")
    problema = [g for g in PROIBIDOS if re.search(g, saida)]
    if p.returncode != 0 or problema:
        print("FALHA na sessao", i, "codigo", p.returncode, problema); falhas += 1
        open(f"falha_{i}.txt", "w").write(entrada)
print(f"{N} sessoes, {falhas} falhas.")
sys.exit(1 if falhas else 0)
