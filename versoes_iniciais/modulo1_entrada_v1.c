/* Modulo 1 - versao inicial (v1): codigo tipico de apostila, SEM guardrails. */
#include <stdio.h>
int main() {
    int codigo, quantidade;
    char nome[30];
    printf("Codigo (1 a 9999): ");
    scanf("%d", &codigo);
    while (codigo < 1 || codigo > 9999) {
        printf("Codigo invalido! Digite novamente: ");
        scanf("%d", &codigo);
    }
    printf("Nome do produto: ");
    scanf("%s", nome);
    printf("Quantidade: ");
    scanf("%d", &quantidade);
    printf("Cadastrado: %d - %s - %d un\n", codigo, nome, quantidade);
    return 0;
}
