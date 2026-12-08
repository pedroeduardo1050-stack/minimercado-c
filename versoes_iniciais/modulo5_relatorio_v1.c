/* Modulo 5 - versao inicial (v1): ticket medio sem protecao contra divisao por zero. */
#include <stdio.h>
int main() {
    int numVendas = 0;
    float faturamento = 0;
    printf("===== RELATORIO DO DIA =====\n");
    printf("Numero de vendas: %d\n", numVendas);
    printf("Faturamento: R$ %.2f\n", faturamento);
    printf("Ticket medio: R$ %.2f\n", faturamento / numVendas);
    return 0;
}
