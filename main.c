
#include "computacao.h"
#include "exibicao.h"

int main()
{
    //DECLARACAO E CONFIGURACAO DE VARIAVEIS
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(TELA_DIMENSAO,TELA_DIMENSAO,"TAMAGOTCHI EM C");
    InitAudioDevice();

    int felicidademax=100;
    int felicidade=felicidademax;
    int fomemax=100;
    int fome=fomemax;
    int barra_felicidade_x = 170;
    int barra_felicidade_y = 470;
    int barra_fome_x = 170;
    int barra_fome_y = 520;
    int moedas=0;
    int volume=-1;
    int cuidado=0;
    int cuidado2=0;
    int tipo = sorteio(10,1);
    int mostrar=1;
    int Tamanho_Guarda_Roupa = 6;
    int IndiceRoupaEmUso=-1;
    int IndicePetEmUso=-1;

    bool botaoC_press=false;
    bool botaoF_press=false;

    GuardaRoupa *acessorios = InicializaGuardaRoupa(Tamanho_Guarda_Roupa);

    double tempo_inicio_aviso;
    float tempo_botao=0.0f;
    char msg[100];
    char nome[11];

    Music musica = LoadMusicStream("musica.ogg");
    musica.looping=true;

    Sound moeda = LoadSound("coin.wav");
    Sound perder = LoadSound("perder.wav");
    Sound comer = LoadSound("comer.wav");
    Sound erro = LoadSound("erro.wav");

    Rectangle FbuttonP = { 200, 580, 96, 96 };
    Rectangle CbuttonP = { 400, 580, 96, 96 };
    Rectangle lojabutton = { 610, 30, 64, 64 };

    Cor_Type cor;
    Pets_Type pet;

    Texture2D loja = LoadTexture("loja.png");
    Texture2D x = LoadTexture("X.png");
    Texture2D coin = LoadTexture("coin_big.png");
    Texture2D smile = LoadTexture("smile.png");
    Texture2D heart = LoadTexture("hungry.png");
    Texture2D darksmile = LoadTexture("darksmile.png");
    Texture2D darkheart = LoadTexture("darkhungry.png");

    double tempo_dano=5.0;
    double recarga_acao=2.0;

    SetTargetFPS(60);

    //AVISO INICIAL
    tempo_inicio_aviso = GetTime();
    while (mostrar==1)
    {
        if (mostrar && (GetTime()-tempo_inicio_aviso>=1.0))
        {
            mostrar=0;
        }

        strcpy(msg,"-> BEM VINDO AO TAMAGOTCHI EM C! \n");
        BeginDrawing();
        ClearBackground(DARKGRAY);

        DrawText(msg, 50,50,25,WHITE);

        strcpy(msg,"-> PARABENS PELO SEU PET ");
        DrawText(msg,50,80,25,WHITE);

        DrawText(nome,50,120,25,WHITE);
        EndDrawing();
    }

    //LIMPEZA SE A JANELA FOR FECHADA
    if (WindowShouldClose())
    {
        UnloadTexture(coin);
        for (int c=0;c<TAMANHO_GUARDA_ROUPA;c++)
        {
            UnloadTexture(acessorios[c].textura);
        }
        for (int c=0;c<TAMANHO_GUARDA_ROUPA;c++)
        {
            UnloadTexture(acessorios[c].textura_maior);
        }
        UnloadTexture(x);
        UnloadTexture(loja);
        UnloadTexture(heart);
        UnloadTexture(smile);
        UnloadTexture(darkheart);
        UnloadTexture(darksmile);
        UnloadSound(pet.som);
        UnloadSound(perder);
        UnloadSound(comer);
        UnloadSound(erro);
        CloseWindow();
        CloseAudioDevice();
        return 0;
    }

    //ESCOLHA DE VOLUME DA MUSICA
    while (!WindowShouldClose() && (volume<0 || volume>1))
    {
        strcpy(msg,"\n-> INFORME O VOLUME DA MUSICA DE FUNDO: \n");
        BeginDrawing();
        DrawText(msg,50,140,25,WHITE);
        strcpy(msg,"\n-> [ 0 ] - BAIXO    [ 1 ] - MEDIO \n");
        DrawText(msg,50,170,25,WHITE);
        EndDrawing();

        if (IsKeyPressed(KEY_KP_0) || IsKeyPressed(KEY_ZERO)){volume=0;}

        else if (IsKeyPressed(KEY_KP_1) || IsKeyPressed(KEY_ONE)){volume=1;}
    }

    //LIMPEZA SE A JANELA FOR FECHADA
    if (WindowShouldClose())
    {
        UnloadTexture(coin);
        for (int c=0;c<TAMANHO_GUARDA_ROUPA;c++)
        {
            UnloadTexture(acessorios[c].textura);
        }
        for (int c=0;c<TAMANHO_GUARDA_ROUPA;c++)
        {
            UnloadTexture(acessorios[c].textura_maior);
        }

        UnloadTexture(x);
        UnloadTexture(loja);
        UnloadTexture(heart);
        UnloadTexture(smile);
        UnloadTexture(darkheart);
        UnloadTexture(darksmile);
        UnloadSound(pet.som);
        UnloadSound(perder);
        UnloadSound(comer);
        UnloadSound(erro);
        CloseWindow();
        CloseAudioDevice();
        return 0;
    }

    if (volume==0){SetMasterVolume(0.5);}
    else if (volume==1){SetMasterVolume(1.0);}

    PlayMusicStream(musica);

    pet=Petfunction(musica);

    cor=Corfunction(musica);

    SetSoundVolume(moeda,2.0);
    SetSoundVolume(pet.som,0.3);
    SetSoundVolume(comer,0.3);
    SetSoundVolume(erro,0.5);
    SetMusicVolume(musica,0.6);


    //INICIALIZAÇÃO DE VARIAVEIS DO TIMER
    double ultimo_dano_fome = GetTime();
    double ultimo_dano_felicidade = GetTime();
    double ultimo_carinho = GetTime();
    double ultima_comida = GetTime();

    PlaySound(pet.som);

    //ESTRUTURA DE REPETICAO DO JOGO
    while (!WindowShouldClose() && felicidade>0 && fome>0)
    {
        Vector2 mouseposi = GetMousePosition();//EXTRAI A POSIÇÃO DO MOUSE EM VECTOR 2 (X,Y)
        bool mousesobrebotaoF = CheckCollisionPointRec(mouseposi,FbuttonP);
        bool mousesobrebotaoC = CheckCollisionPointRec(mouseposi,CbuttonP);
        bool mousesobrebotaoloja = CheckCollisionPointRec(mouseposi,lojabutton);

        double tempo_atual = GetTime();

        UpdateMusicStream(musica);

        if (cuidado>=5)
        {
            cuidado=0;
            moedas+=10;
            PlaySound(moeda);
        }
        if (cuidado2>=15)
        {
            cuidado2=0;
            moedas+=100;
            PlaySound(moeda);
        }

        BeginDrawing();
        ClearBackground(cor.cor_fundo);

        //DESENHO BOTAO LOJA
        DrawTexture(loja,610,30,WHITE);

        //DESENHO MOEDAS
        DrawCoin(coin,moedas);

        //DESENHO BOTAO F
        DrawButton(cor.F_Button_Pressed,cor.F_Button,200,580,&botaoF_press,&tempo_botao);

        //DESENHO BOTAO C
        DrawButton(cor.C_Button_Pressed,cor.C_Button,400,580,&botaoC_press,&tempo_botao);

        //DESENHO PET E MOLDURA
        DrawPet(pet.textura,cor.textura,cor.cor_quadro);

        //DESENHO ROUPA
        DrawAccessories(acessorios,IndiceRoupaEmUso);

        //DESENHO BARRA DE FELICIDADE
        DrawPetLifeBar(smile,darksmile,barra_felicidade_x,barra_felicidade_y,felicidade,felicidademax);

        //DESENHO BARRA DE FOME
        DrawPetLifeBar(heart,darkheart,barra_fome_x,barra_fome_y,fome,fomemax);


        //LOGICA LOJA
        if (IsKeyPressed(KEY_L) || mousesobrebotaoloja && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            IndiceRoupaEmUso=lojafunction(cor.cor_fundo,cor.cor_quadro,musica,acessorios,&moedas,erro);
        }


        //LOGICA DE DANO
        if (tempo_atual-ultimo_dano_felicidade>=tempo_dano)
        {
            felicidade-=10;
            ultimo_dano_felicidade=tempo_atual;
        }
        if (tempo_atual-ultimo_dano_fome>=tempo_dano)
        {
            fome-=10;
            ultimo_dano_fome=tempo_atual;
        }

        //LOGICA DE CARINHO
        if (tempo_atual-ultimo_carinho>=recarga_acao && (IsKeyPressed(KEY_C) || (mousesobrebotaoC && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))))
        {
            if (felicidade<=90)
            {
                felicidade+=10;
                ultimo_dano_felicidade=tempo_atual;
            }
            else
            {felicidade+=(felicidademax-felicidade);}

            //DESENHO BOTAO C
            botaoC_press=true;

            cuidado++;
            cuidado2++;
            PlaySound(pet.som);
            ultimo_carinho=tempo_atual;
        }

        //LOGICA DE ALIMENTAÇÃO
        else if (tempo_atual-ultima_comida>=recarga_acao && (IsKeyPressed(KEY_F) || (mousesobrebotaoF && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))))
        {
            if (fome<=90)
            {
                fome+=10;
            }
            else
            {fome+=(fomemax-fome);}

            //DESENHO BOTAO F
            botaoF_press=true;

            cuidado++;
            cuidado2++;
            PlaySound(comer);
            ultima_comida=tempo_atual;
        }
        EndDrawing();
    }

    //LIMPEZA SE A JANELA FOR FECHADA
    if (WindowShouldClose())
    {
        UnloadTexture(coin);
        for (int c=0;c<TAMANHO_GUARDA_ROUPA;c++)
        {
            UnloadTexture(acessorios[c].textura);
        }
        for (int c=0;c<TAMANHO_GUARDA_ROUPA;c++)
        {
            UnloadTexture(acessorios[c].textura_maior);
        }
        UnloadTexture(cor.textura);
        UnloadTexture(cor.C_Button);
        UnloadTexture(cor.C_Button_Pressed);
        UnloadTexture(cor.F_Button);
        UnloadTexture(cor.F_Button_Pressed);
        UnloadTexture(pet.textura);
        UnloadTexture(pet.textura_olho_fechado);
        UnloadTexture(x);
        UnloadTexture(loja);
        UnloadTexture(heart);
        UnloadTexture(smile);
        UnloadTexture(darkheart);
        UnloadTexture(darksmile);
        UnloadMusicStream(musica);
        UnloadSound(pet.som);
        UnloadSound(perder);
        UnloadSound(comer);
        UnloadSound(erro);
        free(acessorios);
        CloseAudioDevice();
        CloseWindow();
        return 0;
    }

    //GAME OVER
    if (felicidade==0 || fome==0)
    {
        mostrar=1;
        tempo_inicio_aviso = GetTime();
        StopMusicStream(musica);
        while (mostrar==1)
        {
            if (mostrar && (GetTime()-tempo_inicio_aviso>=3.0))
            {
                mostrar=0;
            }

            ClearBackground(cor.cor_fundo);
            strcpy(msg,"-> SEU TAMAGOTCHI NAO FOI BEM TRATADO...\n");
            BeginDrawing();

            DrawText(msg, 50,500,25,WHITE);

            strcpy(msg,"-> CUIDE MELHOR DO SEU PET NA PROXIMA VEZ ");
            DrawText(msg,50,550,25,WHITE);

            DrawPetLose(pet.textura_olho_fechado,cor.cor_quadro);

            EndDrawing();
        }
        PlaySound(perder);
    }

    if (felicidade==0 || fome==0)
    {
        mostrar=1;
        tempo_inicio_aviso = GetTime();
        while (mostrar==1 && !WindowShouldClose())
        {
            if (mostrar && (GetTime()-tempo_inicio_aviso>=3.5))
            {
                mostrar=0;
            }

            BeginDrawing();
            ClearBackground(cor.cor_fundo);
            strcpy(msg,"-> CREDITOS\n");
            DrawText(msg,30,50,25,WHITE);
            strcpy(msg,"-> CARLOS EDUARDO DOS SANTOS ALVES ");
            DrawText(msg,30,80,25,WHITE);
            strcpy(msg,"-> DESENVOLVEDOR INDIE \n INICIANTE, UNIVERSITÁRIO ");
            DrawText(msg,30,110,25,WHITE);
            strcpy(msg,"-> =^o^=");
            DrawText(msg,30,170,25,WHITE);

            EndDrawing();
        }
    }

    //LIMPEZA
    UnloadTexture(coin);
    for (int c=0;c<TAMANHO_GUARDA_ROUPA;c++)
    {
        UnloadTexture(acessorios[c].textura);
    }
    for (int c=0;c<TAMANHO_GUARDA_ROUPA;c++)
    {
        UnloadTexture(acessorios[c].textura_maior);
    }
    UnloadTexture(cor.textura);
    UnloadTexture(cor.C_Button);
    UnloadTexture(cor.C_Button_Pressed);
    UnloadTexture(cor.F_Button);
    UnloadTexture(cor.F_Button_Pressed);
    UnloadTexture(pet.textura);
    UnloadTexture(pet.textura_olho_fechado);
    UnloadTexture(x);
    UnloadTexture(loja);
    UnloadTexture(heart);
    UnloadTexture(smile);
    UnloadTexture(darkheart);
    UnloadTexture(darksmile);
    UnloadMusicStream(musica);
    UnloadSound(pet.som);
    UnloadSound(perder);
    UnloadSound(comer);
    UnloadSound(erro);
    free(acessorios);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
