#include <stdio.h>
#include <stdlib.h>
#include "caminho.h"

void ExibirHistorico(Posicao *P) { 
    while (P != NULL) { 
        printf("(%d, %d)", P->X, P->Y); 
        if (P->Proximo != NULL) printf(" -> "); 
        P = P->Proximo; 
    } 
    printf("\n"); 
}


int main(){
    system("cls");
     Caminho * Messi; 
    Posicao * CRSete; 
    Posicao * Arrascaeta;

    Messi = InicializarCaminho("", -5, 2); 
 
    CRSete = DeterminarFim(Messi); 
    printf("Posicao final: (%d, %d)\n", CRSete->X, CRSete->Y); 
 
 
    Arrascaeta = HistoricoPosicoes(Messi); 
    printf("Historico de posicoes:\n"); 
    ExibirHistorico(Arrascaeta); 
 
 
    printf("Distancia total percorrida: %d\n", CalcularDistanciaTotal(Messi)); 

    DestruirCaminho(Messi);

    return 0;
}