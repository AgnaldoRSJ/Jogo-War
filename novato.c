//============================================================
//
// Desafio pratico nivel novato do jogo war
// jogo vai armazenar a contrução de territorio
// com o pais e suas respectivas informções.
//
//
//==============================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Para strcspn()

#define TOTAL_TERRITORIOS 5

// ---Definição da Estrutura (struct) ---

struct Territorio{
    char nome [30];
    char cor [10];
    int tropas;
};

 

// --- Função Principal (main) ---

int main(){
    struct Territorio territorio[TOTAL_TERRITORIOS];
 
    // --- Cadastras os territorios ---

      printf(" === \nVamos Cadastra os 5 territorios iniciais do nosso mundo! ===\n");
    
    for (int i = 0; i < TOTAL_TERRITORIOS; i++)
    {
      
      printf("\nTerritorio %d\n", i + 1);

      printf("Nome: ");
      scanf("%29s", territorio[i].nome);

      printf("Cor: ");
      scanf("%9s", territorio[i].cor);

      printf("Tropas: ");
      scanf("%d", &territorio[i].tropas );

    }

    // Exibição dos territorios cadastrados
    printf("=== \n TERRITORIOS CADASTRADOS \n ===");

    for (int i = 0; i < TOTAL_TERRITORIOS; i++)
    {
        printf("\nTerritorio %d\n", i + 1);
        printf("Nome: %s\n", territorio[i].nome);
        printf("Cor: %s\n", territorio[i].cor);
        printf("Tropas: %d\n", territorio[i].tropas);
    }
   return 0;   
}