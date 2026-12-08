/*
 * MiniMercado - controle de estoque e caixa de um mercado de bairro.
 * Linguagem C99. Compilar com:
 *   gcc -Wall -Wextra -pedantic -std=c99 -o minimercado main.c
 *
 * Regras de nivel adotadas pela equipe (guardrails do prompt-mestre):
 *  - sem scanf (leitura sempre da linha inteira com getchar);
 *  - sem ponteiros explicitos, sem malloc/free, sem goto, sem recursao;
 *  - todo dinheiro em CENTAVOS (long long); nunca float/double;
 *  - toda divisao protegida contra divisor zero; todo vetor com limite;
 *  - mensagens sem acentos (compatibilidade com qualquer terminal).
 *
 * Organizacao (modulos construidos um a um com a IA):
 *  Modulo 1 - entrada segura de dados
 *  Modulo 2 - produtos e estoque
 *  Modulo 3 - carrinho de venda
 *  Modulo 4 - desconto, juros e pagamento
 *  Modulo 5 - relatorio do dia
 *  Modulo 6 - menus e main
 */
#include <stdio.h>
#include <stdlib.h>   /* somente exit() */
#include <string.h>
#include <ctype.h>

#define MAX_PRODUTOS 50
#define MAX_CARRINHO 20
#define MAX_VENDAS   100
#define TAM_LINHA    64
#define TAM_NOME     31
#define LIMITE_QTD   9999
#define PRECO_MAXIMO 999999LL          /* R$ 9.999,99 em centavos */
#define LIMITE_RECEBIDO 999999999999LL /* R$ 9.999.999.999,99: maior que qualquer total possivel */

/* ------------------------------ estruturas ------------------------------ */
struct Produto {
    int codigo;
    char nome[TAM_NOME];
    long long preco;   /* centavos */
    int estoque;
    int minimo;
    int vendidos;
};

struct ItemCarrinho {
    int indiceProduto; /* posicao do produto no vetor produtos */
    int quantidade;
};

struct Venda {
    long long bruto;
    long long desconto;
    long long juros;
    long long total;
    long long recebido;
    int forma;         /* 1 dinheiro, 2 pix, 3 cartao */
    int parcelas;
    int unidades;
};

/* vetores de estado do sistema (unicas variaveis globais) */
struct Produto produtos[MAX_PRODUTOS];
int totalProdutos = 0;
struct ItemCarrinho carrinho[MAX_CARRINHO];
int totalCarrinho = 0;
struct Venda vendas[MAX_VENDAS];
int totalVendas = 0;

/* ======================================================================== */
/*  MODULO 1 - ENTRADA SEGURA DE DADOS                                      */
/* ======================================================================== */

/* Le uma linha inteira com getchar. Devolve 1 se coube no vetor e 0 se
   houve excesso (o excesso e descartado). No fim da entrada, encerra. */
int ler_linha(char linha[], int tam) {
    int c;
    int n = 0;
    int coube = 1;

    fflush(stdout);
    c = getchar();
    if (c == EOF) {
        printf("\n[Fim da entrada de dados. Programa encerrado.]\n");
        exit(0);
    }
    while (c != '\n' && c != EOF) {
        if (n < tam - 1) {
            linha[n] = (char)c;
            n++;
        } else {
            coube = 0;
        }
        c = getchar();
    }
    if (n > 0 && linha[n - 1] == '\r') {
        n--;
    }
    linha[n] = '\0';
    return coube;
}

/* Remove espacos do inicio e do fim do texto. */
void aparar(char s[]) {
    int ini = 0;
    int fim = (int)strlen(s);
    int i;

    while (s[ini] != '\0' && isspace((unsigned char)s[ini])) {
        ini++;
    }
    while (fim > ini && isspace((unsigned char)s[fim - 1])) {
        fim--;
    }
    for (i = 0; i < fim - ini; i++) {
        s[i] = s[ini + i];
    }
    s[fim - ini] = '\0';
}

/* Devolve 1 se, a partir da posicao inicio, o texto tem 1 ou mais digitos e nada alem disso. */
int so_digitos_de(const char s[], int inicio) {
    int i = inicio;

    if (s[i] == '\0') {
        return 0;
    }
    while (s[i] != '\0') {
        if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

/* Devolve 1 se o texto e formado somente por digitos. */
int so_digitos(const char s[]) {
    return so_digitos_de(s, 0);
}

/* Analisa um inteiro. Devolve 0 se valido (valor em resultado[0]) ou um codigo de erro:
   1 vazio, 2 negativo, 3 nao numerico, 4 numero grande (mais de 9 digitos). */
int interpretar_inteiro(const char s[], int resultado[]) {
    int i;
    int valor = 0;

    if (s[0] == '\0') {
        return 1;
    }
    if (s[0] == '-' && so_digitos_de(s, 1)) {
        return 2;
    }
    if (!so_digitos(s)) {
        return 3;
    }
    if (strlen(s) > 9) {
        return 4;
    }
    for (i = 0; s[i] != '\0'; i++) {
        valor = valor * 10 + (s[i] - '0');
    }
    resultado[0] = valor;
    return 0;
}

/* Pede um inteiro entre min e max, repetindo ate o usuario acertar. */
int ler_inteiro(const char msg[], int min, int max) {
    char buf[TAM_LINHA];
    int resultado[1];
    int erro;

    while (1) {
        printf("%s", msg);
        if (!ler_linha(buf, TAM_LINHA)) {
            printf("  Erro: linha longa demais.\n");
            continue;
        }
        aparar(buf);
        erro = interpretar_inteiro(buf, resultado);
        if (erro == 1) {
            printf("  Erro: voce nao digitou nada.\n");
        } else if (erro == 2) {
            printf("  Erro: numero negativo nao e permitido.\n");
        } else if (erro == 3) {
            printf("  Erro: digite apenas numeros inteiros (sem letras ou simbolos).\n");
        } else if (erro == 4) {
            printf("  Erro: numero grande demais.\n");
        } else if (resultado[0] < min || resultado[0] > max) {
            printf("  Erro: valor fora do limite (de %d a %d).\n", min, max);
        } else {
            return resultado[0];
        }
    }
}

/* Percorre o texto separando parte inteira e centavos. Preenche v[0]=inteiro, v[1]=centavos digitados,
   v[2]=digitos da parte inteira, v[3]=casas decimais, v[4]=separadores. Devolve 1 se so ha digitos e separadores. */
int separar_dinheiro(const char s[], long long v[]) {
    int i;

    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;
    v[4] = 0;
    for (i = 0; s[i] != '\0'; i++) {
        if (isdigit((unsigned char)s[i])) {
            if (v[4] == 0) {
                v[2]++;
                if (v[2] <= 10) {
                    v[0] = v[0] * 10 + (s[i] - '0');
                }
            } else {
                v[3]++;
                if (v[3] <= 2) {
                    v[1] = v[1] * 10 + (s[i] - '0');
                }
            }
        } else if (s[i] == '.' || s[i] == ',') {
            v[4]++;
        } else {
            return 0;
        }
    }
    return 1;
}

/* Analisa um valor em reais (12, 12.5, 12,50) e o converte em centavos.
   Devolve 0 se valido (centavos em resultado[0]) ou codigo de erro:
   1 vazio, 2 negativo, 3 caractere invalido, 4 mais de um separador,
   5 sem parte inteira, 6 sem centavos apos o separador, 7 mais de 2 casas, 8 valor grande. */
int interpretar_dinheiro(const char s[], long long resultado[]) {
    long long v[5];

    if (s[0] == '\0') {
        return 1;
    }
    if (s[0] == '-') {
        return 2;
    }
    if (!separar_dinheiro(s, v)) {
        return 3;
    }
    if (v[4] > 1) {
        return 4;
    }
    if (v[2] == 0) {
        return 5;
    }
    if (v[4] == 1 && v[3] == 0) {
        return 6;
    }
    if (v[3] > 2) {
        return 7;
    }
    if (v[2] > 10) {
        return 8;
    }
    if (v[3] == 1) {
        v[1] = v[1] * 10;
    }
    resultado[0] = v[0] * 100 + v[1];
    return 0;
}

/* Escreve o valor em centavos como "R$ 12,50" no vetor saida (use vetor com 40 posicoes). */
void formatar_dinheiro(long long centavos, char saida[]) {
    long long v = centavos;

    if (v < 0) {
        v = -v;
        sprintf(saida, "-R$ %lld,%02lld", v / 100, v % 100);
    } else {
        sprintf(saida, "R$ %lld,%02lld", v / 100, v % 100);
    }
}

/* Mostra a mensagem de erro correspondente ao codigo de interpretar_dinheiro. */
void erro_dinheiro(int erro) {
    if (erro == 1) {
        printf("  Erro: voce nao digitou nada.\n");
    } else if (erro == 2) {
        printf("  Erro: valor negativo nao e permitido.\n");
    } else if (erro == 3) {
        printf("  Erro: digite um valor como 12 ou 12,50 (sem letras ou simbolos).\n");
    } else if (erro == 4) {
        printf("  Erro: use apenas um separador decimal.\n");
    } else if (erro == 5) {
        printf("  Erro: informe a parte inteira (ex.: 0,50).\n");
    } else if (erro == 6) {
        printf("  Erro: faltam os centavos depois do separador.\n");
    } else if (erro == 7) {
        printf("  Erro: no maximo 2 casas decimais.\n");
    } else {
        printf("  Erro: valor grande demais.\n");
    }
}

/* Pede um valor em reais entre min e max (em centavos) e devolve em CENTAVOS. */
long long ler_dinheiro(const char msg[], long long min, long long max) {
    char buf[TAM_LINHA];
    char a[40];
    char b[40];
    long long resultado[1];
    int erro;

    while (1) {
        printf("%s", msg);
        if (!ler_linha(buf, TAM_LINHA)) {
            printf("  Erro: linha longa demais.\n");
            continue;
        }
        aparar(buf);
        erro = interpretar_dinheiro(buf, resultado);
        if (erro != 0) {
            erro_dinheiro(erro);
        } else if (resultado[0] < min || resultado[0] > max) {
            formatar_dinheiro(min, a);
            formatar_dinheiro(max, b);
            printf("  Erro: valor fora do limite (de %s a %s).\n", a, b);
        } else {
            return resultado[0];
        }
    }
}

/* Pede UMA opcao de 1 caractere e devolve em MAIUSCULA. */
char ler_opcao(const char msg[]) {
    char buf[TAM_LINHA];

    while (1) {
        printf("%s", msg);
        if (!ler_linha(buf, TAM_LINHA)) {
            printf("  Erro: linha longa demais.\n");
            continue;
        }
        aparar(buf);
        if (strlen(buf) != 1) {
            printf("  Erro: digite exatamente 1 caractere.\n");
            continue;
        }
        return (char)toupper((unsigned char)buf[0]);
    }
}

/* Pede um texto de 1 a 30 caracteres (aceita espacos) e guarda em destino[31]. */
void ler_texto(const char msg[], char destino[]) {
    char buf[TAM_LINHA];
    int i;
    int ok;

    while (1) {
        printf("%s", msg);
        if (!ler_linha(buf, TAM_LINHA)) {
            printf("  Erro: texto longo demais (maximo 30 caracteres).\n");
            continue;
        }
        aparar(buf);
        if (buf[0] == '\0') {
            printf("  Erro: o texto nao pode ficar vazio.\n");
            continue;
        }
        if (strlen(buf) > 30) {
            printf("  Erro: texto longo demais (maximo 30 caracteres).\n");
            continue;
        }
        ok = 1;
        for (i = 0; buf[i] != '\0'; i++) {
            if (iscntrl((unsigned char)buf[i])) {
                ok = 0;
            }
        }
        if (ok) {
            strcpy(destino, buf);
            return;
        }
        printf("  Erro: o texto tem caracteres invalidos.\n");
    }
}

/* Pergunta S/N ate receber uma resposta valida. Devolve 1 para S e 0 para N. */
int confirmar(const char msg[]) {
    char c;

    while (1) {
        c = ler_opcao(msg);
        if (c == 'S') {
            return 1;
        }
        if (c == 'N') {
            return 0;
        }
        printf("  Responda S ou N.\n");
    }
}

/* ======================================================================== */
/*  MODULO 2 - PRODUTOS E ESTOQUE                                           */
/* ======================================================================== */

/* Procura o produto pelo codigo. Devolve a posicao no vetor ou -1. */
int buscar_produto(int codigo) {
    int i;

    for (i = 0; i < totalProdutos; i++) {
        if (produtos[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

/* Calcula a situacao do estoque e escreve em saida: ZERADO, BAIXO ou OK. */
void situacao_estoque(int estoque, int minimo, char saida[]) {
    if (estoque == 0) {
        strcpy(saida, "ZERADO");
    } else if (estoque <= minimo) {
        strcpy(saida, "BAIXO");
    } else {
        strcpy(saida, "OK");
    }
}

/* Cadastra um produto novo (codigo unico, nome, preco, estoque e minimo). */
void cadastrar_produto(void) {
    int codigo;
    int k;

    printf("\n--- CADASTRO DE PRODUTO ---\n");
    if (totalProdutos >= MAX_PRODUTOS) {
        printf("Cadastro cheio (maximo de %d produtos).\n", MAX_PRODUTOS);
        return;
    }
    codigo = ler_inteiro("Codigo (1 a 9999): ", 1, 9999);
    if (buscar_produto(codigo) >= 0) {
        printf("Ja existe um produto com o codigo %d. Cadastro cancelado.\n", codigo);
        return;
    }
    k = totalProdutos;
    produtos[k].codigo = codigo;
    ler_texto("Nome (1 a 30 caracteres): ", produtos[k].nome);
    produtos[k].preco = ler_dinheiro("Preco em reais (0,01 a 9999,99): ", 1, PRECO_MAXIMO);
    produtos[k].estoque = ler_inteiro("Estoque inicial (0 a 9999): ", 0, LIMITE_QTD);
    produtos[k].minimo = ler_inteiro("Estoque minimo (0 a 9999): ", 0, LIMITE_QTD);
    produtos[k].vendidos = 0;
    totalProdutos++;
    printf("Produto cadastrado: %d - %s\n", codigo, produtos[k].nome);
}

/* Mostra a tabela de estoque com a situacao de cada produto. */
void listar_estoque(void) {
    int i;
    char preco[40];
    char sit[10];

    printf("\n--- ESTOQUE ---\n");
    if (totalProdutos == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }
    printf("%-6s %-30s %13s %8s %6s  %s\n", "Cod", "Nome", "Preco", "Estoque", "Min", "Situacao");
    for (i = 0; i < totalProdutos; i++) {
        formatar_dinheiro(produtos[i].preco, preco);
        situacao_estoque(produtos[i].estoque, produtos[i].minimo, sit);
        printf("%-6d %-30s %13s %8d %6d  %s\n", produtos[i].codigo, produtos[i].nome,
               preco, produtos[i].estoque, produtos[i].minimo, sit);
    }
}

/* Repoe o estoque de um produto (ate o limite de 9999 unidades). */
void repor_estoque(void) {
    int codigo;
    int k;
    int maximo;

    printf("\n--- REPOSICAO DE ESTOQUE ---\n");
    if (totalProdutos == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }
    codigo = ler_inteiro("Codigo do produto: ", 1, 9999);
    k = buscar_produto(codigo);
    if (k < 0) {
        printf("Produto %d nao encontrado.\n", codigo);
        return;
    }
    maximo = LIMITE_QTD - produtos[k].estoque;
    if (maximo == 0) {
        printf("%s ja esta no limite de %d unidades.\n", produtos[k].nome, LIMITE_QTD);
        return;
    }
    printf("%s: estoque atual %d (cabem mais %d).\n", produtos[k].nome, produtos[k].estoque, maximo);
    produtos[k].estoque += ler_inteiro("Quantidade a repor: ", 1, maximo);
    printf("Novo estoque de %s: %d\n", produtos[k].nome, produtos[k].estoque);
}

/* Carrega 6 produtos de demonstracao (sem repetir codigos ja existentes). */
void carregar_demo(void) {
    int cod[6] = {101, 102, 103, 104, 105, 106};
    char nom[6][TAM_NOME] = {"Arroz 5kg", "Feijao 1kg", "Acucar 1kg",
                             "Oleo de Soja 900ml", "Leite Integral 1L", "Cafe 500g"};
    long long preco[6] = {2490, 899, 549, 849, 549, 1890};
    int est[6] = {40, 30, 4, 0, 60, 12};
    int min[6] = {10, 10, 5, 5, 20, 6};
    int i;
    int k;
    int novos = 0;

    for (i = 0; i < 6; i++) {
        if (buscar_produto(cod[i]) >= 0 || totalProdutos >= MAX_PRODUTOS) {
            continue;
        }
        k = totalProdutos;
        produtos[k].codigo = cod[i];
        strcpy(produtos[k].nome, nom[i]);
        produtos[k].preco = preco[i];
        produtos[k].estoque = est[i];
        produtos[k].minimo = min[i];
        produtos[k].vendidos = 0;
        totalProdutos++;
        novos++;
    }
    printf("Produtos de demonstracao carregados: %d novo(s).\n", novos);
}

/* ======================================================================== */
/*  MODULO 3 - CARRINHO DE VENDA                                            */
/* ======================================================================== */

/* Devolve a linha do carrinho que contem o produto (indice) ou -1. */
int posicao_no_carrinho(int indiceProduto) {
    int i;

    for (i = 0; i < totalCarrinho; i++) {
        if (carrinho[i].indiceProduto == indiceProduto) {
            return i;
        }
    }
    return -1;
}

/* Soma preco x quantidade de todas as linhas do carrinho (em centavos). */
long long calcular_subtotal(void) {
    long long soma = 0;
    int i;

    for (i = 0; i < totalCarrinho; i++) {
        soma += produtos[carrinho[i].indiceProduto].preco * carrinho[i].quantidade;
    }
    return soma;
}

/* Mostra os itens do carrinho e o subtotal. */
void mostrar_carrinho(void) {
    int i;
    int k;
    char preco[40];
    char linha[40];

    printf("\n--- CARRINHO ---\n");
    if (totalCarrinho == 0) {
        printf("Carrinho vazio.\n");
        return;
    }
    printf("%-4s %-30s %5s %13s %13s\n", "Item", "Produto", "Qtd", "Unitario", "Total");
    for (i = 0; i < totalCarrinho; i++) {
        k = carrinho[i].indiceProduto;
        formatar_dinheiro(produtos[k].preco, preco);
        formatar_dinheiro(produtos[k].preco * carrinho[i].quantidade, linha);
        printf("%-4d %-30s %5d %13s %13s\n", i + 1, produtos[k].nome, carrinho[i].quantidade, preco, linha);
    }
    formatar_dinheiro(calcular_subtotal(), linha);
    printf("Subtotal: %s\n", linha);
}

/* Adiciona um produto ao carrinho. O que ja esta no carrinho tambem ocupa o estoque. */
void adicionar_item(void) {
    int codigo;
    int k;
    int pos;
    int ja;
    int disponivel;
    int qtd;
    char msg[80];

    codigo = ler_inteiro("Codigo do produto: ", 1, 9999);
    k = buscar_produto(codigo);
    if (k < 0) {
        printf("Produto %d nao encontrado.\n", codigo);
        return;
    }
    pos = posicao_no_carrinho(k);
    if (pos < 0 && totalCarrinho >= MAX_CARRINHO) {
        printf("Carrinho cheio (maximo de %d itens diferentes).\n", MAX_CARRINHO);
        return;
    }
    ja = (pos >= 0) ? carrinho[pos].quantidade : 0;
    disponivel = produtos[k].estoque - ja;
    if (disponivel <= 0) {
        printf("%s sem unidades disponiveis (estoque %d, no carrinho %d).\n", produtos[k].nome, produtos[k].estoque, ja);
        return;
    }
    sprintf(msg, "%s - quantidade (disponivel: %d): ", produtos[k].nome, disponivel);
    qtd = ler_inteiro(msg, 1, disponivel);
    if (pos >= 0) {
        carrinho[pos].quantidade += qtd;
    } else {
        carrinho[totalCarrinho].indiceProduto = k;
        carrinho[totalCarrinho].quantidade = qtd;
        totalCarrinho++;
    }
    printf("Item adicionado ao carrinho.\n");
}

/* Remove do carrinho a linha de um produto e fecha o buraco no vetor. */
void remover_item(void) {
    int codigo;
    int k;
    int pos;
    int i;

    if (totalCarrinho == 0) {
        printf("Carrinho vazio.\n");
        return;
    }
    codigo = ler_inteiro("Codigo do produto a remover: ", 1, 9999);
    k = buscar_produto(codigo);
    pos = (k >= 0) ? posicao_no_carrinho(k) : -1;
    if (pos < 0) {
        printf("Esse produto nao esta no carrinho.\n");
        return;
    }
    for (i = pos; i < totalCarrinho - 1; i++) {
        carrinho[i] = carrinho[i + 1];
    }
    totalCarrinho--;
    printf("Item removido do carrinho.\n");
}

/* Esvazia o carrinho (nao mexe no estoque). */
void limpar_carrinho(void) {
    totalCarrinho = 0;
}

/* ======================================================================== */
/*  MODULO 4 - DESCONTO, JUROS E PAGAMENTO                                  */
/* ======================================================================== */

/* Percentual de desconto do subtotal: 10% a partir de R$ 300, 5% a partir de R$ 100. */
int percentual_desconto(long long subtotal) {
    if (subtotal >= 30000) {
        return 10;
    }
    if (subtotal >= 10000) {
        return 5;
    }
    return 0;
}

/* Aplica um percentual a um valor, arredondando ao centavo mais proximo. */
long long aplicar_percentual(long long valor, int pct) {
    return (valor * pct + 50) / 100;
}

/* Juros do cartao: 0 ate 3x; acima disso 2% por parcela alem da 3a. */
long long calcular_juros(long long total, int parcelas) {
    if (parcelas <= 3) {
        return 0;
    }
    return aplicar_percentual(total, 2 * (parcelas - 3));
}

/* Mostra as parcelas do cartao (o resto da divisao vai na 1a parcela). */
void mostrar_parcelas(long long total, int parcelas) {
    long long base;
    long long resto;
    char a[40];
    char b[40];

    if (parcelas <= 0) {
        return;
    }
    base = total / parcelas;
    resto = total - base * parcelas;
    formatar_dinheiro(base + resto, a);
    formatar_dinheiro(base, b);
    if (parcelas == 1) {
        printf("A vista no cartao: %s\n", a);
    } else {
        printf("1a parcela: %s e mais %d de %s\n", a, parcelas - 1, b);
    }
}

/* Le o valor recebido em dinheiro. Devolve o valor, ou -1 se o operador voltar ao carrinho. */
long long receber_dinheiro(long long total) {
    long long recebido;
    char a[40];

    while (1) {
        recebido = ler_dinheiro("Valor recebido em dinheiro (0 volta ao carrinho): ", 0, LIMITE_RECEBIDO);
        if (recebido == 0) {
            return -1;
        }
        if (recebido >= total) {
            return recebido;
        }
        formatar_dinheiro(total - recebido, a);
        printf("  Valor insuficiente. Faltam %s.\n", a);
    }
}

/* Imprime o recibo e avisa os produtos com estoque baixo. */
void imprimir_recibo(struct Venda v) {
    int i;
    int k;
    char a[40];
    char b[40];
    char sit[10];

    printf("\n========== RECIBO ==========\n");
    for (i = 0; i < totalCarrinho; i++) {
        k = carrinho[i].indiceProduto;
        formatar_dinheiro(produtos[k].preco * carrinho[i].quantidade, b);
        printf("%3d x %-22s %12s\n", carrinho[i].quantidade, produtos[k].nome, b);
    }
    formatar_dinheiro(v.bruto, a);
    printf("Subtotal:  %s\n", a);
    formatar_dinheiro(v.desconto, a);
    printf("Desconto:  %s\n", a);
    formatar_dinheiro(v.juros, a);
    printf("Juros:     %s\n", a);
    formatar_dinheiro(v.total, a);
    printf("TOTAL:     %s\n", a);
    if (v.forma == 1) {
        formatar_dinheiro(v.recebido, a);
        formatar_dinheiro(v.recebido - v.total, b);
        printf("Dinheiro:  %s   Troco: %s\n", a, b);
    } else if (v.forma == 2) {
        printf("Pagamento: PIX\n");
    } else {
        printf("Pagamento: cartao em %dx\n", v.parcelas);
    }
    printf("============================\n");
    for (i = 0; i < totalCarrinho; i++) {
        k = carrinho[i].indiceProduto;
        situacao_estoque(produtos[k].estoque, produtos[k].minimo, sit);
        if (strcmp(sit, "OK") != 0) {
            printf("ALERTA: %s com estoque %s (%d un).\n", produtos[k].nome, sit, produtos[k].estoque);
        }
    }
}

/* Confirma a venda: baixa o estoque, guarda a venda, imprime o recibo e esvazia o carrinho. */
void efetivar_venda(struct Venda v) {
    int i;
    int k;

    v.unidades = 0;
    for (i = 0; i < totalCarrinho; i++) {
        k = carrinho[i].indiceProduto;
        produtos[k].estoque -= carrinho[i].quantidade;
        produtos[k].vendidos += carrinho[i].quantidade;
        v.unidades += carrinho[i].quantidade;
    }
    vendas[totalVendas] = v;
    totalVendas++;
    imprimir_recibo(v);
    limpar_carrinho();
}

/* Monta a venda: desconto, forma de pagamento, juros e valores. Devolve 1 se ficou pronta. */
int montar_venda(struct Venda vp[]) {
    long long aPagar;
    int pct;
    int forma;
    char a[40];
    char b[40];

    vp[0].bruto = calcular_subtotal();
    pct = percentual_desconto(vp[0].bruto);
    vp[0].desconto = aplicar_percentual(vp[0].bruto, pct);
    aPagar = vp[0].bruto - vp[0].desconto;
    formatar_dinheiro(vp[0].bruto, a);
    formatar_dinheiro(vp[0].desconto, b);
    printf("\nSubtotal: %s | Desconto (%d%%): %s\n", a, pct, b);
    forma = ler_inteiro("Pagamento: 1 Dinheiro, 2 PIX, 3 Cartao, 0 Voltar: ", 0, 3);
    if (forma == 0) {
        return 0;
    }
    vp[0].forma = forma;
    vp[0].parcelas = 1;
    vp[0].juros = 0;
    vp[0].recebido = 0;
    if (forma == 3) {
        vp[0].parcelas = ler_inteiro("Parcelas (1 a 6, 0 volta): ", 0, 6);
        if (vp[0].parcelas == 0) {
            return 0;
        }
        vp[0].juros = calcular_juros(aPagar, vp[0].parcelas);
    }
    vp[0].total = aPagar + vp[0].juros;
    return 1;
}

/* Conduz o pagamento e a confirmacao. Devolve 1 se a venda foi concluida. */
int finalizar_venda(void) {
    struct Venda v[1];
    char a[40];

    if (totalCarrinho == 0) {
        printf("Carrinho vazio: nada para finalizar.\n");
        return 0;
    }
    if (!montar_venda(v)) {
        return 0;
    }
    formatar_dinheiro(v[0].juros, a);
    if (v[0].forma == 3) {
        printf("Juros do parcelamento: %s\n", a);
    }
    formatar_dinheiro(v[0].total, a);
    printf("TOTAL A PAGAR: %s\n", a);
    if (v[0].forma == 1) {
        v[0].recebido = receber_dinheiro(v[0].total);
        if (v[0].recebido < 0) {
            return 0;
        }
        formatar_dinheiro(v[0].recebido - v[0].total, a);
        printf("Troco: %s\n", a);
    } else if (v[0].forma == 3) {
        mostrar_parcelas(v[0].total, v[0].parcelas);
    }
    if (!confirmar("Confirmar a venda? (S/N): ")) {
        printf("Venda nao confirmada. Voltando ao carrinho.\n");
        return 0;
    }
    efetivar_venda(v[0]);
    return 1;
}

/* ======================================================================== */
/*  MODULO 5 - RELATORIO DO DIA                                             */
/* ======================================================================== */

/* Mostra os totais do dia (ticket medio so quando ha vendas). */
void mostrar_totais(void) {
    long long bruto = 0;
    long long desc = 0;
    long long juros = 0;
    long long fat = 0;
    int porForma[4] = {0, 0, 0, 0};
    int i;
    char a[40];

    for (i = 0; i < totalVendas; i++) {
        bruto += vendas[i].bruto;
        desc += vendas[i].desconto;
        juros += vendas[i].juros;
        fat += vendas[i].total;
        porForma[vendas[i].forma]++;
    }
    printf("Numero de vendas: %d\n", totalVendas);
    formatar_dinheiro(bruto, a);
    printf("Total bruto:      %s\n", a);
    formatar_dinheiro(desc, a);
    printf("Descontos:        %s\n", a);
    formatar_dinheiro(juros, a);
    printf("Juros recebidos:  %s\n", a);
    formatar_dinheiro(fat, a);
    printf("FATURAMENTO:      %s\n", a);
    if (totalVendas > 0) {
        formatar_dinheiro(fat / totalVendas, a);
        printf("Ticket medio:     %s\n", a);
    } else {
        printf("Ticket medio:     (sem vendas)\n");
    }
    printf("Dinheiro: %d | PIX: %d | Cartao: %d\n", porForma[1], porForma[2], porForma[3]);
}

/* Mostra o produto mais vendido (considera so quem vendeu pelo menos 1 unidade). */
void mostrar_mais_vendido(void) {
    int i;
    int melhor = -1;

    for (i = 0; i < totalProdutos; i++) {
        if (produtos[i].vendidos > 0 && (melhor < 0 || produtos[i].vendidos > produtos[melhor].vendidos)) {
            melhor = i;
        }
    }
    if (melhor < 0) {
        printf("Produto mais vendido: (nenhum)\n");
    } else {
        printf("Produto mais vendido: %s (%d un)\n", produtos[melhor].nome, produtos[melhor].vendidos);
    }
}

/* Lista os produtos com estoque BAIXO ou ZERADO. */
void listar_reposicao(void) {
    int i;
    int repor = 0;
    char sit[10];

    printf("Produtos para repor:\n");
    for (i = 0; i < totalProdutos; i++) {
        situacao_estoque(produtos[i].estoque, produtos[i].minimo, sit);
        if (strcmp(sit, "OK") != 0) {
            printf("  - %s: %d un (%s)\n", produtos[i].nome, produtos[i].estoque, sit);
            repor++;
        }
    }
    if (repor == 0) {
        printf("  (nenhum)\n");
    }
}

/* Mostra o relatorio do dia completo. */
void relatorio_do_dia(void) {
    printf("\n====== RELATORIO DO DIA ======\n");
    mostrar_totais();
    mostrar_mais_vendido();
    listar_reposicao();
}

/* ======================================================================== */
/*  MODULO 6 - MENUS E MAIN                                                 */
/* ======================================================================== */

/* Mostra o menu principal. */
void mostrar_menu(void) {
    printf("\n=========== MINIMERCADO ===========\n");
    printf(" 1 - Cadastrar produto\n");
    printf(" 2 - Listar estoque\n");
    printf(" 3 - Repor estoque\n");
    printf(" 4 - Nova venda\n");
    printf(" 5 - Relatorio do dia\n");
    printf(" 6 - Carregar produtos de demonstracao\n");
    printf(" S - Sair\n");
}

/* Cancela a venda em andamento (o estoque nao muda). */
void cancelar_venda(void) {
    if (totalCarrinho == 0) {
        printf("Carrinho ja esta vazio.\n");
    } else if (confirmar("Cancelar a venda e esvaziar o carrinho? (S/N): ")) {
        limpar_carrinho();
        printf("Venda cancelada. O estoque nao foi alterado.\n");
    }
}

/* Submenu da venda: A adicionar, R remover, V ver, F finalizar, C cancelar, X voltar. */
void menu_venda(void) {
    char op;
    int fim = 0;

    if (totalProdutos == 0) {
        printf("Cadastre ou carregue produtos antes de vender (opcoes 1 e 6).\n");
        return;
    }
    if (totalVendas >= MAX_VENDAS) {
        printf("Limite de %d vendas por execucao atingido. Veja o relatorio e reinicie.\n", MAX_VENDAS);
        return;
    }
    while (!fim) {
        printf("\n--- VENDA --- (A Adicionar, R Remover, V Ver, F Finalizar, C Cancelar, X Voltar)\n");
        op = ler_opcao("Opcao da venda: ");
        switch (op) {
            case 'A': adicionar_item(); break;
            case 'R': remover_item(); break;
            case 'V': mostrar_carrinho(); break;
            case 'F':
                if (finalizar_venda()) {
                    fim = 1;
                }
                break;
            case 'C': cancelar_venda(); break;
            case 'X': fim = 1; break;
            default: printf("Opcao invalida. Use A, R, V, F, C ou X.\n");
        }
    }
}

/* Programa principal: menu em laco ate o usuario escolher sair. */
int main(void) {
    char op;
    int sair = 0;

    printf("MiniMercado - controle de estoque e caixa\n");
    while (!sair) {
        mostrar_menu();
        op = ler_opcao("Escolha: ");
        switch (op) {
            case '1': cadastrar_produto(); break;
            case '2': listar_estoque(); break;
            case '3': repor_estoque(); break;
            case '4': menu_venda(); break;
            case '5': relatorio_do_dia(); break;
            case '6': carregar_demo(); break;
            case 'S':
                if (totalCarrinho == 0 || confirmar("Ha itens no carrinho. Sair mesmo? (S/N): ")) {
                    sair = 1;
                }
                break;
            default: printf("Opcao invalida. Use 1 a 6 ou S.\n");
        }
    }
    printf("Ate logo!\n");
    return 0;
}
