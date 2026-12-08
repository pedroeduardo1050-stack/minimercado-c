/* Modulo 4 - versao inicial (v1): dinheiro em float. */
#include <stdio.h>
int main() {
    float preco = 5.01f, recebido, total;
    int qtd = 3;
    total = preco * qtd;
    printf("Total da compra: R$ %.2f\n", total);
    printf("Valor recebido: R$ ");
    scanf("%f", &recebido);
    if (recebido >= total) printf("Pagamento aprovado. Troco: R$ %.2f\n", recebido - total);
    else printf("Valor insuficiente!\n");
    return 0;
}
