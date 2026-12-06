#ifndef COMPUTACAO_H_INCLUDED
#define COMPUTACAO_H_INCLUDED

#include <time.h>
#include <stdlib.h>
#include <raylib.h>
#include <string.h>
#define TELA_DIMENSAO 720
#define TAMANHO_GUARDA_ROUPA 9
#define PETS_QNT 18
#define COR_QNT 12

typedef struct guardaroupaestado
{
    int price;
    bool tem;
    bool emuso;
    Texture2D textura;
    Texture2D textura_maior;

}GuardaRoupa;

typedef struct Pets
{
    Texture2D textura;
    Texture2D textura_olho_fechado;
    Sound som;

}Pets_Type;

typedef struct Cor
{
    Texture2D textura;
    Texture2D C_Button;
    Texture2D C_Button_Pressed;
    Texture2D F_Button;
    Texture2D F_Button_Pressed;
    Color cor_fundo;
    Color cor_quadro;

}Cor_Type;

int sorteio (int limit1, int limit2);
GuardaRoupa *InicializaGuardaRoupa (int tamanho);
Texture2D *InicializaPets (int tamanho);
Texture2D *InicializaCor (int tamanho);
int lojafunction (Color cor_fundo, Color cor_quadro, Music musica,GuardaRoupa *acessorios, int *moedas, Sound erro);
Pets_Type Petfunction (Music musica);
Cor_Type Corfunction (Music musica);

#endif // COMPUTACAO_H_INCLUDED
