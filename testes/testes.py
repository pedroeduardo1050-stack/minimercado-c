# -*- coding: utf-8 -*-
"""Suite de testes automatizados do MiniMercado (caixa-preta, via entrada padrao).
Uso: python3 testes.py ../minimercado
Cada teste envia uma sequencia de linhas ao programa e confere trechos da saida."""
import re, subprocess, sys

BIN = sys.argv[1] if len(sys.argv) > 1 else "../minimercado"
GLOBAL_PROIBIDOS = [r"\bnan\b", r"\binf\b", r"R\$ -", r"stack smashing", r"Segmentation",
                    r"runtime error", r"AddressSanitizer", r"Floating point"]

def S(*linhas):
    return "\n".join(linhas) + "\n"

def cad(cod, nome, preco, est, minimo):
    return ["1", str(cod), nome, preco, str(est), str(minimo)]

TESTES = []   # (id, descricao, entrada, [esperados], [proibidos], codigo_saida)
def t(id_, desc, entrada, esperados, proibidos=(), rc=0):
    TESTES.append((id_, desc, entrada, list(esperados), list(proibidos), rc))

# ------------------------------ caminho normal -------------------------------
t("T01", "Demo e listagem com situacoes", S("6", "2", "S"), ["Arroz 5kg", "BAIXO", "ZERADO", "6 novo(s)"])
t("T02", "Cartao 5x com desconto de 5%", S("6","4","A","101","3","A","106","2","F","3","5","S","S"),
  ["Desconto (5%): R$ 5,63", "Juros do parcelamento: R$ 4,27", "TOTAL A PAGAR: R$ 111,14",
   "1a parcela: R$ 22,26 e mais 4 de R$ 22,22"])
t("T03", "Pagamento exato 3 x 5,01 = 15,03", S(*cad(7,"Teste","5.01",10,1), "4","A","7","3","F","1","15.03","S","S"),
  ["TOTAL A PAGAR: R$ 15,03", "Troco: R$ 0,00"], ["insuficiente"])
t("T04", "Faixa de desconto de 10%", S("6","4","A","101","13","F","2","S","S"),
  ["Desconto (10%): R$ 32,37", "TOTAL A PAGAR: R$ 291,33"])
t("T05", "Pagamento por PIX", S("6","4","A","102","2","F","2","S","S"), ["Pagamento: PIX", "TOTAL:     R$ 17,98"])
t("T06", "Cartao em 3x sem juros", S("6","4","A","101","2","F","3","3","S","S"),
  ["Juros:     R$ 0,00", "cartao em 3x", "1a parcela: R$ 16,60 e mais 2 de R$ 16,60"])
t("T07", "Cadastro de produto valido", S(*cad(10,"Arroz","25.90",10,2), "2", "S"),
  ["Produto cadastrado: 10 - Arroz", "R$ 25,90"])
t("T08", "Reposicao de estoque", S("6","3","103","20","2","S"),
  ["Novo estoque de Acucar 1kg: 24"], [])
t("T09", "Relatorio apos 2 vendas", S("6","4","A","102","2","F","1","20","S",
                                       "4","A","105","1","F","2","S","5","S"),
  ["Numero de vendas: 2", "FATURAMENTO:      R$ 23,47", "Ticket medio:     R$ 11,73",
   "Produto mais vendido: Feijao 1kg (2 un)", "Dinheiro: 1 | PIX: 1 | Cartao: 0"])
t("T10", "Listar estoque vazio", S("2", "S"), ["Nenhum produto cadastrado"])
t("T11", "Carga de demonstracao nao duplica", S("6", "6", "S"), ["6 novo(s)", "0 novo(s)"])

# --------------------------------- bordas -----------------------------------
t("B01", "Letras no lugar do codigo (abc)", S("1","abc","5","Arroz","10","5","1","S"),
  ["digite apenas numeros inteiros", "Produto cadastrado: 5 - Arroz"])
t("B02", "Relatorio sem nenhuma venda", S("5","S"), ["(sem vendas)", "Produto mais vendido: (nenhum)"])
t("B03", "Letra minuscula 's' encerra", S("s"), ["Ate logo!"])
t("B04", "Espacos ao redor de '  s  '", S("  s  "), ["Ate logo!"])
t("B05", "Nome com 60 e com 200 letras", S("1","5","A"*60,"B"*200,"Arroz","10","5","1","S"),
  ["texto longo demais", "Produto cadastrado: 5 - Arroz"])
t("B06", "Nome com espaco", S(*cad(5,"Arroz Integral","9.90",10,2), "2", "S"), ["Arroz Integral"])
t("B07", "Nome vazio e so espacos", S("1","5","","   ","Arroz","10","5","1","S"),
  ["o texto nao pode ficar vazio", "Produto cadastrado: 5 - Arroz"])
t("B08", "Quantidade negativa na reposicao", S("6","3","101","-5","5","S"),
  ["numero negativo nao e permitido", "Novo estoque de Arroz 5kg: 45"])
t("B09", "Simbolos no codigo", S("6","3","@#$","101","1","S"), ["digite apenas numeros inteiros"])
t("B10", "Precos invalidos (0, -3, 1,234, 1,2,3, abc)", S("1","5","Arroz","0","-3","1.234","1,2,3","abc","12,5","10","2","2","S"),
  ["valor fora do limite", "valor negativo nao e permitido", "no maximo 2 casas decimais",
   "use apenas um separador decimal", "digite um valor como", "R$ 12,50"])
t("B11", "Codigo repetido", S("6","1","101","S"), ["Ja existe um produto com o codigo 101"])
t("B12", "Reposicao de produto inexistente", S("6","3","999","S"), ["Produto 999 nao encontrado"])
t("B13", "Estoque 5: adicionar 3 e depois 3", S(*cad(8,"Teste","1",5,1),"4","A","8","3","A","8","3","2","V","X","2","S"),
  ["disponivel: 2", "fora do limite (de 1 a 2)", "re:Teste +5 "], ["-1"])
t("B14", "Produto zerado no carrinho", S("6","4","A","104","X","S"), ["sem unidades disponiveis"])
t("B15", "Finalizar carrinho vazio", S("6","4","F","X","S"), ["nada para finalizar"])
t("B16", "Dinheiro insuficiente", S("6","4","A","102","1","F","1","5","10","S","S"),
  ["Faltam R$ 3,99", "Troco: R$ 1,01"])
t("B17", "Cancelar nao altera o estoque", S("6","4","A","101","10","C","S","X","2","S"),
  ["Venda cancelada", "re:Arroz 5kg +R\\$ 24,90 +40 "])
t("B18", "Remover item do carrinho", S("6","4","A","101","2","A","102","1","R","101","V","X","S"),
  ["Item removido", "Subtotal: R$ 8,99"])
t("B19", "Sair com itens no carrinho pede confirmacao", S("6","4","A","101","1","X","S","N","S","S"),
  ["Ha itens no carrinho", "Ate logo!"])
t("B20", "Fim da entrada (EOF) no meio do cadastro", S("1","5"), ["Fim da entrada de dados"])
t("B21", "'13' numa linha do menu", S("13","S"), ["digite exatamente 1 caractere"], ["CADASTRO", "--- VENDA"])
t("B22", "Palavra 'sair' no menu", S("sair","S"), ["digite exatamente 1 caractere"])
t("B23", "Numero de 30 e de 70 digitos", S("1","9"*30,"7"*70,"5","Arroz","10","5","1","S"),
  ["numero grande demais", "linha longa demais", "Produto cadastrado: 5 - Arroz"])
t("B24", "Reposicao acima do limite de 9999", S("6","3","105","10000","9939","3","105","S"),
  ["fora do limite (de 1 a 9939)", "ja esta no limite de 9999"])
t("B25", "Venda sem produtos cadastrados", S("4","S"), ["Cadastre ou carregue produtos"])
t("B26", "Opcoes invalidas no submenu de venda", S("6","4","Z","XX","X","S"),
  ["Opcao invalida. Use A, R, V", "digite exatamente 1 caractere"])

# B27: 21 itens diferentes no carrinho (limite 20)
e27 = []
for i in range(1, 22): e27 += cad(i, f"P{i}", "1", 100, 1)
e27 += ["4"]
for i in range(1, 22): e27 += ["A", str(i), "1"]
e27 += ["X", "S", "S"]
t("B27", "21o item diferente no carrinho", S(*e27), ["Carrinho cheio (maximo de 20 itens diferentes)"])

# B28: 51o produto (limite 50)
e28 = []
for i in range(1, 51): e28 += cad(i, f"P{i}", "1", 1, 0)
e28 += ["1", "S"]
t("B28", "51o produto cadastrado", S(*e28), ["Cadastro cheio (maximo de 50 produtos)"])

# B29: 101a venda (limite 100)
e29 = cad(1, "Bala", "0.01", 9999, 0)
for i in range(100): e29 += ["4", "A", "1", "1", "F", "2", "S"]
e29 += ["4", "5", "S"]
t("B29", "101a venda no mesmo dia", S(*e29), ["Limite de 100 vendas", "Numero de vendas: 100"])

t("B30", "Venda gigante: 9999 un x R$ 9.999,99",
  S(*cad(1,"Ouro","9999.99",9999,0), "4","A","1","9999","F","1","90000000","S","S"),
  ["TOTAL A PAGAR: R$ 89990910,01", "Troco: R$ 9089,99"])

# -------------------------------- execucao ----------------------------------
def rodar(entrada):
    try:
        p = subprocess.run([BIN], input=entrada.encode(), capture_output=True, timeout=5)
        return p.returncode, (p.stdout + p.stderr).decode("utf-8", "replace")
    except subprocess.TimeoutExpired:
        return "TIMEOUT", ""

def conferir(trecho, saida):
    if trecho.startswith("re:"):
        return re.search(trecho[3:], saida) is not None
    return trecho in saida

falhas = 0
for id_, desc, entrada, esp, proib, rc in TESTES:
    codigo, saida = rodar(entrada)
    erros = []
    if codigo != rc: erros.append(f"codigo de saida {codigo} (esperado {rc})")
    for e in esp:
        if not conferir(e, saida): erros.append(f"faltou: {e!r}")
    for p in proib:
        if conferir(p, saida): erros.append(f"nao devia aparecer: {p!r}")
    for g in GLOBAL_PROIBIDOS:
        if re.search(g, saida): erros.append(f"padrao proibido: {g}")
    print(f"[{'OK ' if not erros else 'FALHA'}] {id_}  {desc}")
    for e in erros: print("        ->", e)
    falhas += bool(erros)
print(f"\n{len(TESTES) - falhas} de {len(TESTES)} testes aprovados.")
sys.exit(1 if falhas else 0)
