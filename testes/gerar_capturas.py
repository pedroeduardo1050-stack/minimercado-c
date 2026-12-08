# -*- coding: utf-8 -*-
"""Roda sessoes REAIS do programa num pseudo-terminal e desenha a transcricao como imagem PNG.
O texto digitado aparece em verde. Uso: python3 gerar_capturas.py ../minimercado ../capturas"""
import os, pty, select, sys, termios, time
from PIL import Image, ImageDraw, ImageFont

BIN = os.path.abspath(sys.argv[1]); OUT = sys.argv[2]
os.makedirs(OUT, exist_ok=True)

def sessao(entradas):
    pid, fd = pty.fork()
    if pid == 0:
        os.execv(BIN, [BIN])
    attr = termios.tcgetattr(fd); attr[3] &= ~termios.ECHO; termios.tcsetattr(fd, termios.TCSANOW, attr)
    seg = []
    def ler(espera):
        buf = b""
        while True:
            r, _, _ = select.select([fd], [], [], espera)
            if not r: break
            try: d = os.read(fd, 4096)
            except OSError: return buf, True
            if not d: return buf, True
            buf += d
        return buf, False
    for linha in entradas + [None]:
        b, fim = ler(0.12)
        if b: seg.append(("out", b.decode("utf-8", "replace").replace("\r", "")))
        if fim or linha is None: break
        seg.append(("in", linha)); os.write(fd, (linha + "\n").encode())
    try:
        os.kill(pid, 9); os.waitpid(pid, 0)
    except (ChildProcessError, ProcessLookupError): pass
    os.close(fd)
    return seg

def linhas_de(seg):
    linhas = [[]]
    for tipo, txt in seg:
        if tipo == "out":
            partes = txt.split("\n")
            for i, p in enumerate(partes):
                if i > 0: linhas.append([])
                if p: linhas[-1].append((p, "t"))
        else:
            linhas[-1].append((txt, "g")); linhas.append([])
    return [l for l in linhas]

def texto(l): return "".join(t for t, _ in l)

def desenhar(linhas, arq, titulo="MiniMercado - terminal"):
    f = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 15)
    fb = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf", 13)
    cw = f.getlength("M"); lh = 21; pad = 16; barra = 30
    cols = max(60, max(len(texto(l)) for l in linhas) + 2)
    W = int(cols * cw + 2 * pad); H = barra + pad * 2 + lh * len(linhas)
    im = Image.new("RGB", (W, H), "#1e1e1e"); d = ImageDraw.Draw(im)
    d.rectangle([0, 0, W, barra], fill="#323232")
    for i, c in enumerate(("#ff5f56", "#ffbd2e", "#27c93f")): d.ellipse([12 + i * 20, 9, 24 + i * 20, 21], fill=c)
    d.text((W // 2 - len(titulo) * 4, 8), titulo, font=fb, fill="#aaaaaa")
    y = barra + pad
    for l in linhas:
        x = pad
        for t, k in l:
            d.text((x, y), t, font=f, fill="#7ee787" if k == "g" else "#d4d4d4"); x += cw * len(t)
        y += lh
    im.save(os.path.join(OUT, arq))

def cortar(linhas, ini=None, fim=None):
    a = 0; b = len(linhas)
    if ini is not None:
        for i, l in enumerate(linhas):
            if ini in texto(l): a = i; break
    if fim is not None:
        for i in range(len(linhas) - 1, -1, -1):
            if fim in texto(linhas[i]): b = i + 1; break
    return linhas[a:b]

# 1) estoque com demonstracao
L = linhas_de(sessao(["6", "2", "S"]))
desenhar(cortar(L, "Escolha: 6", "Oleo de Soja"), "print1_estoque_demo.png")

# 2) e 3) tres vendas + relatorio
v = ["6",
     "4", "A", "101", "3", "A", "105", "1", "A", "102", "4", "V", "F", "1", "50", "120", "S",
     "4", "A", "102", "1", "F", "2", "S",
     "4", "A", "101", "3", "A", "106", "2", "F", "3", "5", "S",
     "5", "S"]
L = linhas_de(sessao(v))
desenhar(cortar(cortar(L, "Escolha: 4", "Dinheiro:  R$ 120,00"), None, None), "print2_venda_dinheiro.png")
desenhar(cortar(L, "RELATORIO DO DIA", "(ZERADO)"), "print3_relatorio_dia.png")
desenhar(cortar(L, "Escolha: 5"), "_tmp_final.png")  # apoio

# 4) casos de borda no cadastro
b = ["1", "abc", "-5", "10000", "5", "", "B" * 40, "Arroz Integral", "0", "abc", "1.234", "12,50",
     "-1", "99999999999", "10", "2", "S"]
L = linhas_de(sessao(b))
desenhar(cortar(L, "CADASTRO", "Produto cadastrado"), "print4_casos_de_borda.png")

# 5) estoque 5: 3 + 3
e = ["1", "8", "Teste", "1", "5", "1", "4", "A", "8", "3", "A", "8", "3", "2", "V", "X", "S"]
L = linhas_de(sessao(e))
desenhar(cortar(L, "--- VENDA", "Subtotal: R$ 5,00"), "print5_estoque_vs_carrinho.png")

# 6) pagamento exato 3 x 5,01
p = ["1", "7", "Teste", "5.01", "10", "1", "4", "A", "7", "3", "F", "1", "15.03", "S", "S"]
L = linhas_de(sessao(p))
desenhar(cortar(L, "--- VENDA", "Dinheiro:"), "print6_pagamento_exato.png")

# 7) relatorio sem vendas e 's' minusculo
L = linhas_de(sessao(["5", "s"]))
desenhar(cortar(L, "MiniMercado -", "Ate logo!"), "print7_relatorio_sem_vendas.png")
os.remove(os.path.join(OUT, "_tmp_final.png"))
print("capturas geradas")
