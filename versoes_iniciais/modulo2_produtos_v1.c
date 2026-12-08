/* Modulo 2 - versao inicial (v1): logica correta, mas com ponteiros (fora do nivel da turma). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { int codigo; char nome[31]; float preco; int estoque, minimo; } Produto;
Produto produtos[50]; int totalProdutos = 0;

const char *situacao_estoque(const Produto p) {
    if (p.estoque == 0) return "ZERADO";
    if (p.estoque <= p.minimo) return "BAIXO";
    return "OK";
}
void carregar_demo(void) {
    static const char *nom[] = {"Arroz 5kg", "Feijao 1kg", "Acucar 1kg"};
    int i;
    for (i = 0; i < 3; i++) {
        Produto *p = &produtos[totalProdutos++];
        p->codigo = 101 + i; strcpy(p->nome, nom[i]); p->preco = 5.5f; p->estoque = 10 * i; p->minimo = 5;
    }
}
int main(void) {
    int i;
    carregar_demo();
    for (i = 0; i < totalProdutos; i++)
        printf("%d %s %d %s\n", produtos[i].codigo, produtos[i].nome, produtos[i].estoque, situacao_estoque(produtos[i]));
    return 0;
}
