#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOME 30
#define MAX_COR 10

// Struct do território
typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR];
    int tropas;
} Territorio;

// Função para cadastrar territórios
void cadastrarTerritorios(Territorio *mapa, int n) {
    for (int i = 0; i < n; i++) {
        printf("\n--- Territorio %d ---\n", i);

        printf("Nome: ");
        scanf(" %[^\n]", mapa[i].nome);

        printf("Cor do exercito: ");
        scanf(" %[^\n]", mapa[i].cor);

        printf("Quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
    }
}

// Função para exibir territórios
void exibirTerritorios(Territorio *mapa, int n) {
    printf("\n===== MAPA ATUAL =====\n");
    for (int i = 0; i < n; i++) {
        printf("[%d] %s | Cor: %s | Tropas: %d\n",
               i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

// Função de ataque
void atacar(Territorio *atacante, Territorio *defensor) {
    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("\n--- BATALHA ---\n");
    printf("Atacante (%s) tirou: %d\n", atacante->nome, dadoAtacante);
    printf("Defensor (%s) tirou: %d\n", defensor->nome, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf(">>> Atacante venceu!\n");

        // Conquista território
        strcpy(defensor->cor, atacante->cor);

        int tropasTransferidas = atacante->tropas / 2;
        defensor->tropas = tropasTransferidas;
        atacante->tropas -= tropasTransferidas;

    } else {
        printf(">>> Defensor venceu!\n");

        // Atacante perde 1 tropa
        if (atacante->tropas > 1) {
            atacante->tropas--;
        }
    }
}

// Liberação de memória
void liberarMemoria(Territorio *mapa) {
    free(mapa);
}

int main() {
    int n;
    int atacante, defensor;

    srand(time(NULL));

    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &n);

    // Alocação dinâmica
    Territorio *mapa = (Territorio *) malloc(n * sizeof(Territorio));

    if (mapa == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    cadastrarTerritorios(mapa, n);

    int opcao;

    do {
        printf("\n===== MENU =====\n");
        printf("1 - Exibir territorios\n");
        printf("2 - Atacar\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                exibirTerritorios(mapa, n);
                break;

            case 2:
                exibirTerritorios(mapa, n);

                printf("\nEscolha o indice do atacante: ");
                scanf("%d", &atacante);

                printf("Escolha o indice do defensor: ");
                scanf("%d", &defensor);

                // Validação
                if (atacante == defensor) {
                    printf("Erro: nao pode atacar o mesmo territorio!\n");
                } else if (strcmp(mapa[atacante].cor, mapa[defensor].cor) == 0) {
                    printf("Erro: territorios da mesma cor!\n");
                } else if (mapa[atacante].tropas < 2) {
                    printf("Erro: tropas insuficientes para atacar!\n");
                } else {
                    atacar(&mapa[atacante], &mapa[defensor]);
                }

                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    liberarMemoria(mapa);

    return 0;
}