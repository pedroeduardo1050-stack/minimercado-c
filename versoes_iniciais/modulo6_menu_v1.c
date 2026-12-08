/* Modulo 6 - versao inicial (v1): menu com scanf(" %c"). */
#include <stdio.h>
int main() {
    char op;
    do {
        printf("\n1-Cadastrar 2-Listar 3-Vender S-Sair\nOpcao: ");
        scanf(" %c", &op);
        switch (op) {
            case '1': printf("[cadastro]\n"); break;
            case '2': printf("[listagem]\n"); break;
            case '3': printf("[venda]\n"); break;
            case 'S': printf("Encerrando...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (op != 'S');
    return 0;
}
