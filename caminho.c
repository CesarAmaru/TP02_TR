#include "caminho.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

Caminho * InicializarCaminho(const char *Sequencia, int xInicial, int yInicial){
    if (Sequencia == NULL)
    {
        printf("\nErro ao inicializar caminho!"); 
        return NULL;
    }
    
    Caminho *cam = (Caminho *) malloc(sizeof(Caminho));
    if (!cam)
    {
        printf("\nFALHA AO ALOCAR MEMORIA!!!"); 
        return NULL;
    }
    Posicao *posAtual = (Posicao *) malloc(sizeof(Posicao));
    if (!posAtual)
    {
        printf("\nFALHA AO ALOCAR MEMORIA!!!"); 
        return NULL;
    }
    
    cam->Inicio = NULL; 
    cam->Historico = NULL; 
    cam->Instrucoes = NULL; 
    cam->N = 0;

    posAtual->X = xInicial; 
    posAtual->Y = yInicial; 
    posAtual->Proximo = NULL;
    cam->Historico = posAtual; 
    cam->Inicio = posAtual;

    Posicao *posVariavel = posAtual;
    Comando *comandos = NULL;
    
    for (int i = 0; Sequencia[i] != '\0'; i++){
        char dir = Sequencia[i];
        if (dir != 'N' && dir != 'S' && dir != 'L' && dir != 'O' ){
            printf("\nComando \"%c\" invalido! Comandos aceitos: [N, S, L, O]\n", Sequencia[i]);
            DestruirCaminho(cam);
            return NULL;
        } 

        Comando *comTemp = (Comando *) malloc(sizeof(Comando));
        if (!comTemp) return NULL;
        
        comTemp->Direcao = dir; 
        comTemp->Proximo = NULL;
        if (comandos == NULL)
            cam->Instrucoes = comTemp;
        else 
            comandos->Proximo = comTemp;
        comandos = comTemp;

        Posicao *posTemp = (Posicao *) malloc(sizeof(Posicao));
        posTemp->X = posVariavel->X; 
        posTemp->Y = posVariavel->Y; 
        posTemp->Proximo = NULL;

        if (dir == 'N') posTemp->Y +=1;
        if (dir == 'S') posTemp->Y -=1;
        if (dir == 'L') posTemp->X +=1;
        if (dir == 'O') posTemp->X -=1;

        posVariavel->Proximo = posTemp;
        posVariavel = posTemp;

        cam->N++;
    }

    cam->Fim = posVariavel;
    return cam;
}

void DestruirCaminho(Caminho * C){
    if (C == NULL){
        printf("\nERRO CAMINHO INEXISTE - DestruirCaminho"); return;
    }

    while (C->Historico != NULL)
    {
        Posicao *temp = C->Historico;
        C->Historico = C->Historico->Proximo;
        free(temp);
    }
    
    while (C->Instrucoes!= NULL)
    {
        Comando *temp = C->Instrucoes;
        C->Instrucoes = C->Instrucoes->Proximo;
        free(temp);
    }

    free(C);
}

Posicao * DeterminarFim(Caminho * C){
    if (C == NULL)
    {
        printf("ERRO CAMINHO INEXISTENTE - DeterminarFim"); return NULL;
    }

    return C->Fim;
}

Posicao * HistoricoPosicoes(Caminho * C){
    if (C == NULL)
    {
        printf("ERRO CAMINHO INEXISTENTE - HistoricoPosicoes"); return NULL;
    }

    return C->Historico;
}

int ContarInstrucoes(Caminho * C){
    if (C == NULL)
    {
        printf("ERRO CAMINHO INEXISTENTE - ContarInstrucoes"); return -1;
    }

    return C->N;
}

int CalcularDistanciaTotal(Caminho * C){
    if (C == NULL)
    {
        printf("ERRO CAMINHO INEXISTENTE - CalcularDistanciaTotal"); return -1;
    }

    return C->N;
}

double CalcularDistanciaGeometrica(Caminho * C){
    if (C == NULL)
    {
        printf("ERRO CAMINHO INEXISTENTE - CalcularDistanciaGeometrica"); return -1.0;
    }

    double N;
    N = (sqrt((pow(C->Inicio->X - C->Fim->X, 2)) + (pow(C->Inicio->Y - C->Fim->Y, 2))));

    return N;
}

int CalcularDistanciaManhattan(Caminho * C){
    if (C == NULL)
    {
        printf("ERRO CAMINHO INEXISTENTE - CalcularDistanciaManhattan"); return -1;
    }
    
    int N;
    N = abs(C->Inicio->X - C->Fim->X) + abs(C->Inicio->Y - C->Fim->Y);

    return N;
}