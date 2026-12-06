#include "computacao.h"

int sorteio (int limit1, int limit2)
{
    srand(time(NULL));

    int num = rand()%limit1+limit2;

    return num;
}
GuardaRoupa *InicializaGuardaRoupa (int tamanho)
{
    GuardaRoupa *acessorios = (GuardaRoupa*)malloc(TAMANHO_GUARDA_ROUPA*sizeof(GuardaRoupa));
    for (int c=0;c<TAMANHO_GUARDA_ROUPA;c++)
    {
        acessorios[c].tem=false;
        acessorios[c].emuso=false;
    }

    acessorios[0].price = 150;
    acessorios[1].price = 500;
    acessorios[2].price = 300;
    acessorios[3].price = 150;
    acessorios[4].price = 250;
    acessorios[5].price = 100;
    acessorios[6].price = 150;
    acessorios[7].price = 250;
    acessorios[8].price = 100;

    acessorios[0].textura = LoadTexture ("florview.png");
    acessorios[1].textura = LoadTexture ("coroaview.png");
    acessorios[2].textura = LoadTexture ("oculosview.png");
    acessorios[3].textura = LoadTexture ("chifresview.png");
    acessorios[4].textura = LoadTexture ("chapeu_bruxaview.png");
    acessorios[5].textura = LoadTexture ("plantaview.png");
    acessorios[6].textura = LoadTexture ("coroa_floresview.png");
    acessorios[7].textura = LoadTexture ("antenaview.png");
    acessorios[8].textura = LoadTexture ("lacoview.png");

    acessorios[0].textura_maior = LoadTexture ("flor.png");
    acessorios[1].textura_maior = LoadTexture ("coroa.png");
    acessorios[2].textura_maior = LoadTexture ("oculos.png");
    acessorios[3].textura_maior = LoadTexture ("chifres.png");
    acessorios[4].textura_maior = LoadTexture ("chapeu_bruxa.png");
    acessorios[5].textura_maior = LoadTexture ("planta.png");
    acessorios[6].textura_maior = LoadTexture ("coroa_flores.png");
    acessorios[7].textura_maior = LoadTexture ("antena.png");
    acessorios[8].textura_maior = LoadTexture ("laco.png");

    return acessorios;
}

Texture2D *InicializaPets (int tamanho)
{
    Texture2D *pets = (Texture2D*)malloc(tamanho * sizeof(Texture2D));;

    pets[0] = LoadTexture ("KITTY.png");
    pets[1] = LoadTexture ("MILO.png");
    pets[2] = LoadTexture ("OREO.png");
    pets[3] = LoadTexture ("PANTHERA.png");
    pets[4] = LoadTexture ("PEPITO.png");
    pets[5] = LoadTexture ("PO.png");
    pets[6] = LoadTexture ("URSO_PARDO.png");
    pets[7] = LoadTexture ("URSO_POLAR.png");
    pets[8] = LoadTexture ("LEO.png");
    pets[9] = LoadTexture ("LULU.png");
    pets[10] = LoadTexture ("ADELA.png");
    pets[11] = LoadTexture ("PEIXE.png");
    pets[12] = LoadTexture ("CAPIVARA_MORANGO.png");
    pets[13] = LoadTexture ("COCO.png");
    pets[14] = LoadTexture ("PORCO.png");
    pets[15] = LoadTexture ("VACA.png");
    pets[16] = LoadTexture ("PASCAL.png");
    pets[17] = LoadTexture ("ARARA.png");

    return pets;
}

Texture2D *InicializaCor (int tamanho)
{
    Texture2D *cor = (Texture2D*)malloc(tamanho*sizeof(Texture2D));

    cor[0] = LoadTexture ("FUNDO1.png");
    cor[1] = LoadTexture ("FUNDO2.png");
    cor[2] = LoadTexture ("FUNDO3.png");
    cor[3] = LoadTexture ("FUNDO4.png");
    cor[4] = LoadTexture ("FUNDO5.png");
    cor[5] = LoadTexture ("FUNDO6.png");
    cor[6] = LoadTexture ("FUNDO7.png");
    cor[7] = LoadTexture ("FUNDO8.png");
    cor[8] = LoadTexture ("FUNDO9.png");
    cor[9] = LoadTexture ("FUNDO10.png");
    cor[10] = LoadTexture ("FUNDO11.png");
    cor[11] = LoadTexture ("FUNDO12.png");

    return cor;
}

int lojafunction (Color cor_fundo, Color cor_quadro, Music musica,GuardaRoupa *acessorios, int *moedas, Sound erro)
{
    Texture2D coin = LoadTexture("coin.png");
    Texture2D xbtn = LoadTexture("X.png");
    Rectangle xbutton = {55,50,64,64};

    int espaco = 24;
    int qnt_colunas = 3;
    int qnt_linhas = 3;
    int blocotamanho = 128;
    int moeda_largura = coin.width;

    int startx = ((TELA_DIMENSAO-(qnt_colunas*blocotamanho))-((qnt_colunas-1)*espaco))/2;
    int starty = ((TELA_DIMENSAO-(qnt_linhas*blocotamanho))-((qnt_linhas-1)*espaco))/2;

    int IndiceRoupaEmUso=-1;
    int c=0;

    while (1)
    {
        UpdateMusicStream(musica);
        Vector2 mouseposi = GetMousePosition(); //EXTRAI A POSIÇÃO DO MOUSE EM VECTOR 2 (X,Y)
        bool mousesobrebotaoX = CheckCollisionPointRec(mouseposi,xbutton);

        if (mousesobrebotaoX && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){break;}
        if (WindowShouldClose()){break;}

        BeginDrawing();
        ClearBackground(cor_fundo);
        DrawTexture(xbtn,55,50,WHITE);
        DrawText("LOJA",(TELA_DIMENSAO/2)-(MeasureText("LOJA",50)/2),50,50,WHITE);

        for (int i=0;i<TAMANHO_GUARDA_ROUPA;i++)
        {
            //Descobre linha e coluna atuais
            int col = i%qnt_colunas;
            int lin = i/qnt_colunas;

            //Calcula onde fica cada caixa
            int caixaX = startx+col*(espaco+blocotamanho);
            int caixaY = starty+lin*(espaco+blocotamanho);

            //Cria e desenha caixa de colisao
            Rectangle roupa_botao = {caixaX,caixaY,(float)blocotamanho,(float)blocotamanho};
            DrawRectangleRec(roupa_botao,cor_quadro);

            //Calcula coordenadas do item baseado em suas dimensões
            int roupaX = caixaX+(blocotamanho-acessorios[i].textura.width)/2;
            int roupaY = caixaY+(blocotamanho-acessorios[i].textura.height-16)/2;

            DrawTexture(acessorios[i].textura,roupaX,roupaY,WHITE);

            //Calcula coordenadas do texto baseado em suas dimensões
            int textoY = caixaY+(blocotamanho-28);
            int textoCentroX = caixaX+(blocotamanho)/2;

            //Retangulo botao equipar
            Rectangle equipar = {textoCentroX-60,textoY-4,120,25};
            int largura_equipar = MeasureText("EQUIPAR?",20);
            int largura_equipado = MeasureText("EQUIPADO",20);
            int largura_preco = MeasureText(TextFormat("%d",acessorios[i].price),20);

            if (!acessorios[i].tem)
            {
                DrawText(TextFormat("%d",acessorios[i].price),textoCentroX-((largura_preco+moeda_largura)/2),textoY,20,WHITE);
                DrawTexture(coin,textoCentroX+(largura_preco+2*(moeda_largura))/2,textoY,WHITE);

                if (CheckCollisionPointRec(mouseposi,roupa_botao) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    if (*moedas>=acessorios[i].price)
                    {
                        *moedas-=acessorios[i].price;
                        acessorios[i].tem=true;
                    }
                    else {PlaySound(erro);}
                }
            }
            else if (acessorios[i].tem && !acessorios[i].emuso)
            {
                DrawRectangleRec(equipar,cor_fundo);
                DrawText("EQUIPAR?",textoCentroX-(largura_equipar/2),textoY,20,WHITE);
                if (CheckCollisionPointRec(mouseposi,equipar) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    for (c=0;c<TAMANHO_GUARDA_ROUPA;c++)
                    {
                        if (acessorios[c].emuso){acessorios[c].emuso=false;}
                    }
                    acessorios[i].emuso=true;
                }
            }
            else if (acessorios[i].emuso)
            {
                DrawText("EQUIPADO",textoCentroX-(largura_equipado/2),textoY,20,WHITE);
                if (CheckCollisionPointRec(mouseposi,equipar) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    acessorios[i].emuso=false;
                }
            }
        }
        EndDrawing();
    }

    UnloadTexture(coin);
    UnloadTexture(xbtn);

    for (c=0;c<TAMANHO_GUARDA_ROUPA;c++)
    {
        if (acessorios[c].emuso){IndiceRoupaEmUso=c; break;}
    }

    return IndiceRoupaEmUso;
}

Pets_Type Petfunction (Music musica)
{
    Texture2D xbtn = LoadTexture("X.png");
    Rectangle xbutton = {55,50,64,64};
    Texture2D *pets =InicializaPets(PETS_QNT);
    Pets_Type escolhido;

    int indice = 0;
    int espaco = 32;
    int qnt_colunas = 6;
    int qnt_linhas = 3;
    int blocotamanho = 84;

    int startx = ((TELA_DIMENSAO-(qnt_colunas*blocotamanho))-((qnt_colunas-1)*espaco))/2;
    int starty = ((TELA_DIMENSAO-(qnt_linhas*blocotamanho))-((qnt_linhas-1)*espaco))/2;

    bool jaescolheu=false;
    int c=0;
    int i;

    while (!jaescolheu)
    {
        UpdateMusicStream(musica);
        Vector2 mouseposi = GetMousePosition(); //EXTRAI A POSIÇÃO DO MOUSE EM VECTOR 2 (X,Y)

        if (WindowShouldClose()){break;}


        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawTexture(xbtn,55,50,WHITE);
        DrawText("PERSONALIZAR",(TELA_DIMENSAO/2)-(MeasureText("PERSONALIZAR",50)/2),50,50,WHITE);

        for (i=0;i<PETS_QNT;i++)
        {
            //Descobre linha e coluna atuais
            int col = i%qnt_colunas;
            int lin = i/qnt_colunas;

            //Calcula onde fica cada caixa
            int caixaX = startx+col*(espaco+blocotamanho);
            int caixaY = starty+lin*(espaco+blocotamanho);

            //Cria e desenha caixa de colisao
            Rectangle pet_botao = {caixaX,caixaY,(float)blocotamanho,(float)blocotamanho};
            DrawRectangleRec(pet_botao,GRAY);

            //Calcula coordenadas do pet baseado em suas dimensões
            int petX = caixaX+(blocotamanho-pets[i].width)/2;
            int petY = caixaY+(blocotamanho-pets[i].height-16)/2;

            DrawTexture(pets[i],petX,petY,WHITE);

            //Calcula coordenadas do texto baseado em suas dimensões
            int textoY = caixaY+(blocotamanho-28);
            int textoCentroX = caixaX+(blocotamanho)/2;

            if (CheckCollisionPointRec(mouseposi,pet_botao) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                indice=i;
                jaescolheu=true;
            }
        }
        EndDrawing();
    }

    switch (indice)
    {
        case 0:
            escolhido.textura = LoadTexture ("KITTY_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("KITTY_OLHO_FECHADO.png");
            escolhido.som = LoadSound("miado.wav");
            break;
        case 1:
            escolhido.textura = LoadTexture ("MILO_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("MILO_OLHO_FECHADO.png");
            escolhido.som = LoadSound("miado.wav");
            break;
        case 2:
            escolhido.textura = LoadTexture ("OREO_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("OREO_OLHO_FECHADO.png");
            escolhido.som = LoadSound("miado.wav");
            break;
        case 3:
            escolhido.textura = LoadTexture ("PANTHERA_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("PANTHERA_OLHO_FECHADO.png");
            escolhido.som = LoadSound("miado.wav");
            break;
        case 4:
            escolhido.textura = LoadTexture ("PEPITO_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("PEPITO_OLHO_FECHADO.png");
            escolhido.som = LoadSound("miado.wav");
            break;
        case 5:
            escolhido.textura = LoadTexture ("PO_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("PO_OLHO_FECHADO.png");
            escolhido.som = LoadSound("rugido_urso.wav");
            break;
        case 6:
            escolhido.textura = LoadTexture ("URSO_PARDO_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("URSO_PARDO_OLHO_FECHADO.png");
            escolhido.som = LoadSound("rugido_urso.wav");
            break;
        case 7:
            escolhido.textura = LoadTexture ("URSO_POLAR_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("URSO_POLAR_OLHO_FECHADO.png");
            escolhido.som = LoadSound("rugido_urso.wav");
            break;
        case 8:
            escolhido.textura = LoadTexture ("LEO_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("LEO_OLHO_FECHADO.png");
            escolhido.som = LoadSound("latido.wav");
            break;
        case 9:
            escolhido.textura = LoadTexture ("LULU_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("LULU_OLHO_FECHADO.png");
            escolhido.som = LoadSound("latido.wav");
            break;
        case 10:
            escolhido.textura = LoadTexture ("ADELA_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("ADELA_OLHO_FECHADO.png");
            escolhido.som = LoadSound("bolhas.wav");
            break;
        case 11:
            escolhido.textura = LoadTexture ("PEIXE_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("PEIXE_OLHO_FECHADO.png");
            escolhido.som = LoadSound("bolhas.wav");
            break;
        case 12:
            escolhido.textura = LoadTexture ("CAPIVARA_MORANGO_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("CAPIVARA_MORANGO_OLHO_FECHADO.png");
            escolhido.som = LoadSound("grunhido.wav");
            break;
        case 13:
            escolhido.textura = LoadTexture ("COCO_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("COCO_OLHO_FECHADO.png");
            escolhido.som = LoadSound("grunhido.wav");
            break;
        case 14:
            escolhido.textura = LoadTexture ("PORCO_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("PORCO_OLHO_FECHADO.png");
            escolhido.som = LoadSound("ronco_porco.wav");
            break;
        case 15:
            escolhido.textura = LoadTexture ("VACA_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("VACA_OLHO_FECHADO.png");
            escolhido.som = LoadSound("mugido.wav");
            break;
        case 16:
            escolhido.textura = LoadTexture ("PASCAL_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("PASCAL_OLHO_FECHADO.png");
            escolhido.som = LoadSound("coaxar.wav");
            break;
        case 17:
            escolhido.textura = LoadTexture ("ARARA_GRANDE.png");
            escolhido.textura_olho_fechado = LoadTexture ("ARARA_OLHO_FECHADO.png");
            escolhido.som = LoadSound("grasnido.wav");
            break;
    }

    for (c=0;c<PETS_QNT;c++)
    {
        UnloadTexture(pets[c]);
    }
    free(pets);
    UnloadTexture(xbtn);
    return escolhido;
}


Cor_Type Corfunction (Music musica)
{
    Texture2D xbtn = LoadTexture("X.png");
    Rectangle xbutton = {55,50,64,64};
    Texture2D *cor=InicializaCor(COR_QNT);
    Cor_Type escolhido;

    int espaco = 32;
    int qnt_colunas = 4;
    int qnt_linhas = 3;
    int blocotamanho = 84;
    int indice;

    int startx = ((TELA_DIMENSAO-(qnt_colunas*blocotamanho))-((qnt_colunas-1)*espaco))/2;
    int starty = ((TELA_DIMENSAO-(qnt_linhas*blocotamanho))-((qnt_linhas-1)*espaco))/2;

    bool jaescolheu=false;
    int c=0;
    int i;

    while (!jaescolheu)
    {
        UpdateMusicStream(musica);
        Vector2 mouseposi = GetMousePosition(); //EXTRAI A POSIÇÃO DO MOUSE EM VECTOR 2 (X,Y)

        if (WindowShouldClose()){break;}

        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawTexture(xbtn,55,50,WHITE);
        DrawText("PERSONALIZAR",(TELA_DIMENSAO/2)-(MeasureText("PERSONALIZAR",50)/2),50,50,WHITE);

        for (i=0;i<COR_QNT;i++)
        {
            //Descobre linha e coluna atuais
            int col = i%qnt_colunas;
            int lin = i/qnt_colunas;

            //Calcula onde fica cada caixa
            int caixaX = startx+col*(espaco+blocotamanho);
            int caixaY = starty+lin*(espaco+blocotamanho);

            //Cria e desenha caixa de colisao
            Rectangle cor_botao = {caixaX,caixaY,(float)blocotamanho,(float)blocotamanho};
            DrawRectangleRec(cor_botao,GRAY);

            //Calcula coordenadas do pet baseado em suas dimensões
            int corX = caixaX+(blocotamanho-cor[i].width)/2;
            int corY = caixaY+(blocotamanho-cor[i].height)/2;

            DrawTexture(cor[i],corX,corY,WHITE);

            //Calcula coordenadas do texto baseado em suas dimensões
            int textoY = caixaY+(blocotamanho-28);
            int textoCentroX = caixaX+(blocotamanho)/2;

            if (CheckCollisionPointRec(mouseposi,cor_botao) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                indice=i;
                jaescolheu=true;
                break;
            }
        }
        EndDrawing();
    }

    switch (indice)
    {
        case 0:
        escolhido.textura = LoadTexture ("FUNDO1_GRANDE.png");
        escolhido.C_Button = LoadTexture ("OLIVECBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("OLIVECBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("OLIVEFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("OLIVEFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){141,133,59,255};
        escolhido.cor_quadro = CLITERAL(Color){172,165,99,255};
        break;

        case 1:
        escolhido.textura = LoadTexture ("FUNDO2_GRANDE.png");
        escolhido.C_Button = LoadTexture ("GREENCBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("GREENCBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("GREENFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("GREENFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){116,118,77,255};
        escolhido.cor_quadro = CLITERAL(Color){140,142,95,255};
        break;

        case 2:
        escolhido.textura = LoadTexture ("FUNDO3_GRANDE.png");
        escolhido.C_Button = LoadTexture ("YELLOWCBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("YELLOWCBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("YELLOWFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("YELLOWFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){199,166,121,255};
        escolhido.cor_quadro = CLITERAL(Color){232,196,126,255};
        break;

        case 3:
        escolhido.textura = LoadTexture ("FUNDO4_GRANDE.png");
        escolhido.C_Button = LoadTexture ("PURPLECBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("PURPLECBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("PURPLEFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("PURPLEFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){89,69,91,255};
        escolhido.cor_quadro = CLITERAL(Color){146,127,152,255};
        break;

        case 4:
        escolhido.textura = LoadTexture ("FUNDO5_GRANDE.png");
        escolhido.C_Button = LoadTexture ("PINKCBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("PINKCBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("PINKFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("PINKFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){208,143,143,255};
        escolhido.cor_quadro = CLITERAL(Color){176,114,114,255};
        break;

        case 5:
        escolhido.textura = LoadTexture ("FUNDO6_GRANDE.png");
        escolhido.C_Button = LoadTexture ("BLUECBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("BLUECBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("BLUEFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("BLUEFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){115,137,154,255};
        escolhido.cor_quadro = CLITERAL(Color){77,92,104,255};
        break;

        case 6:
        escolhido.textura = LoadTexture ("FUNDO7_GRANDE.png");
        escolhido.C_Button = LoadTexture ("TURQUOISECBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("TURQUOISECBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("TURQUOISEFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("TURQUOISEFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){106,132,123,255};
        escolhido.cor_quadro = CLITERAL(Color){149,175,166,255};
        break;

        case 7:
        escolhido.textura = LoadTexture ("FUNDO8_GRANDE.png");
        escolhido.C_Button = LoadTexture ("REDCBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("REDCBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("REDFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("REDFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){165,25,25,255};
        escolhido.cor_quadro = CLITERAL(Color){217,67,67,255};
        break;

        case 8:
        escolhido.textura = LoadTexture ("FUNDO9_GRANDE.png");
        escolhido.C_Button = LoadTexture ("ANILCBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("ANILCBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("ANILFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("ANILFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){51,49,92,255};
        escolhido.cor_quadro = CLITERAL(Color){81,78,150,255};
        break;

        case 9:
        escolhido.textura = LoadTexture ("FUNDO10_GRANDE.png");
        escolhido.C_Button = LoadTexture ("LIGHTBLUECBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("LIGHTBLUECBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("LIGHTBLUEFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("LIGHTBLUEFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){77,171,203,255};
        escolhido.cor_quadro = CLITERAL(Color){87,190,223,255};
        break;

        case 10:
        escolhido.textura = LoadTexture ("FUNDO11_GRANDE.png");
        escolhido.C_Button = LoadTexture ("ORANGECBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("ORANGECBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("ORANGEFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("ORANGEFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){189,119,34,255};
        escolhido.cor_quadro = CLITERAL(Color){227,159,70,255};
        break;

        case 11:
        escolhido.textura = LoadTexture ("FUNDO12_GRANDE.png");
        escolhido.C_Button = LoadTexture ("MAGENTACBUTTON.png");
        escolhido.C_Button_Pressed = LoadTexture ("MAGENTACBUTTON_PRESSED.png");
        escolhido.F_Button = LoadTexture ("MAGENTAFBUTTON.png");
        escolhido.F_Button_Pressed = LoadTexture ("MAGENTAFBUTTON_PRESSED.png");
        escolhido.cor_fundo = CLITERAL(Color){99,25,68,255};
        escolhido.cor_quadro = CLITERAL(Color){156,57,113,255};
        break;
    }

    for (c=0;c<COR_QNT;c++)
    {
        UnloadTexture(cor[c]);
    }
    free(cor);
    UnloadTexture(xbtn);

    return escolhido;
}
