/* Modulo 3 - versao inicial (v1): valida a quantidade so contra o estoque total. */
#include <stdio.h>
int main() {
    int estoque = 5, qtd, carrinho[20], n = 0, i, vendidas = 0;
    char op;
    do {
        printf("Quantidade a adicionar (estoque %d): ", estoque);
        scanf("%d", &qtd);
        if (qtd > 0 && qtd <= estoque) {
            carrinho[n++] = qtd;
            printf("Item adicionado ao carrinho.\n");
        } else printf("Quantidade invalida.\n");
        printf("Adicionar mais (s/n)? ");
        scanf(" %c", &op);
    } while (op == 's');
    for (i = 0; i < n; i++) vendidas += carrinho[i];
    estoque -= vendidas;
    printf("Venda finalizada. Unidades vendidas: %d | Estoque restante: %d\n", vendidas, estoque);
    return 0;
}
