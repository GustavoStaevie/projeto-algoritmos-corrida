#include "raylib.h"
#include <stdio.h>
#include <math.h>
#include <time.h>
#define MAP_WIDTH 80
#define MAP_HEIGHT 20
#define CARCOMP tileWidth * 1.5
#define CARLARG tileHeight * 0.5

//tela menu
#define TELA_MENU 0
#define TELA_JOGO 1
#define TELA_FINAL 2
#define TELA_CONTAGEM 3

//definição dos itens a serem coletados
#define QTDCAIXAS 3
#define ITEM_VAZIO 0
#define ITEM_ARMA 1
#define ITEM_ESCUDO 2
#define ITEM_BOMBA 3
#define ITEM_VELOCIDADE 4

//projeteis
#define MAX_PROJE 5
#define VELO_PROJE 15

//velocidade
#define BOOST_TEMPO 5.0
#define ACELERACAO_PLAYER_BOOST 9.2

//escudo
#define ESCUDO_TEMPO 8.0

//bombas
#define MAX_BOMBAS 5

//constantes do movimento
#define VELO_ROT_PLAYER 192.0 //velocidade de giro (vai ta em graus por segundos)
#define ACELERACAO_PLAYER 4.6 //aceleração por blocos
#define FREIO_PLAYER 3.0 //meio que a "força" do freio
#define PLAYER_ATRITO 0.95


//structs
#include "str_car.h"
#include "str_iten.h"
#include "str_game.h"

//headers
#include "carregar_mapa.h"
#include "rotatepoint.h"
#include "spawncaixa.h"
#include "colisoes.h"
#include "salvarjogo.h"
#include "carregarjogo.h"
#include "resetarjogo.h"


int main(void)
{
    SetRandomSeed(time(NULL));

    SetConfigFlags(FLAG_WINDOW_UNDECORATED);
    InitWindow(0, 0, "Rock N Roll Racing");
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();
    const int hudHeight = 50;

    // Área útil para o mapa (resto da tela)
    const int mapAreaHeight = screenHeight - hudHeight;

    // Cada célula do mapa vai ocupar:
    const float tileWidth = (float)screenWidth / MAP_WIDTH;   // 800 / 80 = 10
    const float tileHeight = (float)mapAreaHeight / MAP_HEIGHT; // 400 / 20 = 20

    //InitWindow(screenWidth, screenHeight, "Rock N Roll Racing");
    InitAudioDevice(); //inicializa o audio

    Music musicaFundo = LoadMusicStream("assets/sons/musicaFundo.mp3");
    Sound fxTiro = LoadSound("assets/sons/tiro.wav");
    Sound fxExplosao = LoadSound("assets/sons/explosao.wav");
    Sound fxCaixa = LoadSound("assets/sons/caixa.wav");
    Sound fxColisao = LoadSound("assets/sons/colisao.wav");
    Sound fxPower = LoadSound("assets/sons/power.wav");
    Sound fxEscudo = LoadSound("assets/sons/escudo.wav");
    Sound fxBotarBomba = LoadSound("assets/sons/botarbomba.wav");

    SetSoundVolume(fxTiro, 0.02);
    SetSoundVolume(fxExplosao, 0.02);
    SetSoundVolume(fxCaixa, 0.02);
    SetSoundVolume(fxColisao, 0.02);
    SetSoundVolume(fxPower, 0.02);
    SetSoundVolume(fxEscudo, 0.02);
    SetSoundVolume(fxBotarBomba, 0.02);

    PlayMusicStream(musicaFundo);
    SetMusicVolume(musicaFundo, 0.017);

    Texture2D textPlayer = LoadTexture("assets/imagens/carroplayer.png");
    Texture2D textInimigo = LoadTexture("assets/imagens/carroinimigo.png");

    SetTargetFPS(60);
    GAME game = {0};

    game.player.health = 100;
    game.inimigo.health =100;
    game.player.speed = 0.0;
    game.inimigo.speed = 0.0;
    game.player.angle = 360.0;
    game.inimigo.angle = 360.0;
    game.inimigo.itemUseTimer = 0.0;
    //game.laps =0;
    //game.playerTravaDaLc = false;
    game.player.laps =0;
    game.player.travaLC = false;
    game.inimigo.laps = 0;
    game.inimigo.travaLC = false;

    int telaAtual = TELA_MENU; //vai controlar a tela (0 1 2)
    int vencedor = 0; //1 = player, 2 = inimigo

    resetarJogo(&game, 1);

    ///jogador e inimigo vao começar com inventario vazio
    //game.player.inventario = ITEM_VAZIO;
    //game.inimigo.inventario = ITEM_VAZIO;

    while (!WindowShouldClose())
    {
        UpdateMusicStream(musicaFundo); //isso mantem a musica tocando

        float deltaT = GetFrameTime();

        switch(telaAtual)
        {
        case TELA_MENU:
        {
            if(IsKeyPressed(KEY_ONE))
            {
                resetarJogo(&game, 1);
                telaAtual = TELA_CONTAGEM;
            }
            if(IsKeyPressed(KEY_TWO))
            {
                resetarJogo(&game, 2);
                telaAtual = TELA_CONTAGEM;
            }
            if(IsKeyPressed(KEY_THREE))
            {
                resetarJogo(&game, 3);
                telaAtual = TELA_CONTAGEM;
            }
            if(IsKeyPressed(KEY_C))
            {
                if(carregarJogo(&game, "savegame.bin"))
                {
                    telaAtual = TELA_JOGO;
                }
            }
            if(IsKeyPressed(KEY_S))
            {
                salvarJogo(&game, "savegame.bin");
            }
            if(IsKeyPressed(KEY_Q))
            {
                CloseWindow();
                return 0;
            }
        }
        break;
        case TELA_CONTAGEM:
        {
            game.timerContagem -= deltaT;
            if(game.timerContagem <= 1.0)
            {
                telaAtual = TELA_JOGO;
            }
        }
        break;

        case TELA_JOGO:
        {
            if(game.timerContagem > 0 )
            {
                game.timerContagem -= deltaT;
            }
            if(IsKeyPressed(KEY_P))
            {
                telaAtual = TELA_MENU;
            }

            ///atualização do boost de velocidade player
            if(game.player.boostTime > 0)
            {
                game.player.boostTime -= deltaT;

                if (game.player.boostTime < 0)
                {
                    game.player.boostTime = 0;
                }
            }
            ///atualização do escudo player
            if(game.player.escudoTime > 0)
            {
                game.player.escudoTime -= deltaT;
                if(game.player.escudoTime < 0 )
                {
                    game.player.escudoTime = 0;
                }
            }

            ///atualização do boost de velocidade inimigo
            if(game.inimigo.boostTime >0)
            {
                game.inimigo.boostTime -= deltaT;
                if(game.inimigo.boostTime < 0)
                {
                    game.inimigo.boostTime = 0;
                }
            }
            ///atualizacao do escudo inimigo
            if(game.inimigo.escudoTime > 0)
            {
                game.inimigo.escudoTime -= deltaT;
                if(game.inimigo.escudoTime < 0)
                {
                    game.inimigo.escudoTime =0;
                }
            }


            ///Parte da rotação do carro: se A ou leftarrow
            if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
            {
                game.player.angle -= VELO_ROT_PLAYER * deltaT; //subtrai o angulo para girar para esquerda
            }
            ///Parte da rotação do carro: se D ou rigtharrow
            if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
            {
                game.player.angle += VELO_ROT_PLAYER * deltaT; //soma o angulo para girar para direita
            }

            ///Parte de aceleração: se W ou uparrow
            if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
            {
                if(game.player.boostTime > 0)
                {
                    game.player.speed += ACELERACAO_PLAYER_BOOST * deltaT;
                }
                else
                {
                    game.player.speed += ACELERACAO_PLAYER * deltaT; //aceleração normal do carro
                }

            }
            ///Parte de desaceleração: se S ou downarrow
            else if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
            {
                game.player.speed -= FREIO_PLAYER * deltaT;
            }
            else
            {
                game.player.speed *= PLAYER_ATRITO;
            }

            ///lógica para interação com os itens
            if(IsKeyPressed(KEY_SPACE))
            {
                if(game.player.inventario == ITEM_ARMA) //verifica se o player esta com a arma
                {
                    game.player.inventario = ITEM_VAZIO; //se positivo, o player fica com o item vazio, pois atirou

                    for(int i =0; i<MAX_PROJE; i++)
                    {
                        if(game.projeteis[i].ativo == false)
                        {
                            game.projeteis[i].ativo = true;
                            game.projeteis[i].position = game.player.position;
                            game.projeteis[i].angle = game.player.angle;
                            game.projeteis[i].donoTiro = 1; //dono do tiro eh o player

                            PlaySound(fxTiro);

                            break; //dispara apenas um e sai do for
                        }
                    }
                }
                else if (game.player.inventario == ITEM_VELOCIDADE)
                {
                    game.player.boostTime = BOOST_TEMPO;
                    game.player.inventario = ITEM_VAZIO; //consome o item depois de usar

                    PlaySound(fxPower);
                }
                else if(game.player.inventario == ITEM_ESCUDO)
                {
                    game.player.escudoTime = ESCUDO_TEMPO;//ativa o "timer do escudo"
                    game.player.inventario = ITEM_VAZIO;

                    PlaySound(fxEscudo);
                }
                else if(game.player.inventario == ITEM_BOMBA)
                {
                    game.player.inventario = ITEM_VAZIO;

                    for(int i =0; i<MAX_BOMBAS; i++)
                    {
                        if(game.bombas[i].active == false)
                        {
                            game.bombas[i].position.x = game.player.position.x - cos(game.player.angle*DEG2RAD);
                            game.bombas[i].position.y = game.player.position.y - sin(game.player.angle*DEG2RAD);
                            game.bombas[i].active = true; //a bomba eh colocada um pouco atras da onde o jogador esta
                            //game.bombas[i].position = game.player.position;
                            game.bombas[i].donoBomba = 1;// dono da bomba eh o player que apertou espaço

                            PlaySound(fxBotarBomba);
                            break;
                        }
                    }
                }
            }

            ///colisão:
            float dx = cos(game.player.angle * DEG2RAD) * game.player.speed * deltaT;
            float dy = sin(game.player.angle * DEG2RAD) * game.player.speed * deltaT;

            float novoX = game.player.position.x + dx;
            float novoY = game.player.position.y + dy;

            if(!ehParede(&game, novoX, game.player.position.y))
            {
                game.player.position.x = novoX;

            }
            else
            {
                game.player.speed *= -0.1;
            }
            if(!ehParede(&game, game.player.position.x, novoY))
            {
                game.player.position.y = novoY;
            }
            else
            {
                game.player.speed *= -0.1;
            }

            ///atualização da posição dos projeteis

            for(int i =0; i<MAX_PROJE; i++)
            {
                if(game.projeteis[i].ativo)
                {
                    float dx = cos(game.projeteis[i].angle * DEG2RAD) * VELO_PROJE * deltaT;
                    float dy = sin(game.projeteis[i].angle * DEG2RAD) * VELO_PROJE * deltaT;

                    float novoX = game.projeteis[i].position.x + dx;
                    float novoY = game.projeteis[i].position.y + dy;

                    //verifica se o projetil bate na parede
                    if(ehParede(&game, novoX, novoY))
                    {
                        game.projeteis[i].ativo = false;
                    }
                    else
                    {
                        game.projeteis[i].position.x = novoX; //se nao bateu atualiza normal
                        game.projeteis[i].position.y = novoY;
                    }
                }

            }

            ///Lógica da linha de chegada:

            int playerMapX = (int)game.player.position.x;
            int playerMapY = (int)game.player.position.y;
            //garantir que as coordenas iniciais do player estajam dentro do mapa;
            if (playerMapX >= 0 && playerMapX < MAP_WIDTH && playerMapY >=0 && playerMapY < MAP_HEIGHT)
            {

                char tileAtual = game.map[playerMapY][playerMapX]; //pega a posição atual do player nas coord do mapa.
                if(tileAtual == 'L' || tileAtual == 'l')
                {
                    if(!game.player.travaLC)
                    {
                        game.player.laps++;
                        game.player.travaLC = true;
                    }

                }
                else //se o jogador estiver fora da linha de chegada desliga a trava
                {
                    game.player.travaLC = false;
                }
            }
            int inimigoMapX = game.inimigo.position.x;
            int inimigoMapY = game.inimigo.position.y;

            if(inimigoMapX >= 0 && inimigoMapX < MAP_WIDTH && inimigoMapY >= 0 && inimigoMapY < MAP_HEIGHT)
            {
                char tile = game.map[inimigoMapY][inimigoMapX];
                if(tile == 'L' || tile == 'l')
                {
                    if(!game.inimigo.travaLC)
                    {
                        game.inimigo.laps++;
                        game.inimigo.travaLC = true;
                    }
                }
                else
                {
                    game.inimigo.travaLC = false;
                }
            }


            ///caixas
            for (int i = 0; i < QTDCAIXAS; i++)
            {
                // Se a caixa está ativa
                if (game.caixas[i].active)
                {
                    // Pega a posição do jogador e da caixa no grid
                    int playerMapX = (int)game.player.position.x;
                    int playerMapY = (int)game.player.position.y;
                    int caixaMapX = (int)game.caixas[i].position.x;
                    int caixaMapY = (int)game.caixas[i].position.y;

                    // Se as posições no grid forem as mesmas, houve colisão
                    if (playerMapX == caixaMapX && playerMapY == caixaMapY)
                    {
                        // Só coleta se o inventário do jogador estiver vazio
                        if (game.player.inventario == ITEM_VAZIO)
                        {
                            // Pega um item aleatório (1, 2, 3 ou 4)
                            game.player.inventario = GetRandomValue(ITEM_ARMA, ITEM_VELOCIDADE); //função GetRandomValue(min, max)

                            // "Desativa" a caixa e manda ela spawnar em outro lugar
                            game.caixas[i].active = false;
                            SpawnCaixaDeItem(&game, &game.caixas[i]);
                            PlaySound(fxCaixa);
                        }
                    }

                    //logica para o inimigo:
                    int inimigoMapX = game.inimigo.position.x;
                    int inimigoMapY = game.inimigo.position.y;

                    if(inimigoMapX == caixaMapX && inimigoMapY == caixaMapY)
                    {
                        if(game.inimigo.inventario == ITEM_VAZIO)
                        {
                            game.inimigo.inventario = GetRandomValue(ITEM_ARMA, ITEM_VELOCIDADE);
                            game.inimigo.itemUseTimer = GetRandomValue(10, 30) / 10.0;

                            //respawna a caixa depois:
                            game.caixas[i].active = false;
                            SpawnCaixaDeItem(&game, &game.caixas[i]);
                            PlaySound(fxCaixa);
                        }
                    }
                }
            }

            // Configuração dos Sensores
            float sensorAlcanceFrente = 6.0f;
            float sensorAlcanceLados  = 4.5f;
            float sensorAnguloAbertura = 30.0f;

            Vector2 pPos = game.inimigo.position;
            float pAngle = game.inimigo.angle;

            // 2. CÁLCULO DOS VETORES DOS SENSORES
            Vector2 pFrente =
            {
                pPos.x + cos(pAngle * DEG2RAD) * sensorAlcanceFrente,
                pPos.y + sin(pAngle * DEG2RAD) * sensorAlcanceFrente
            };

            Vector2 pEsq =
            {
                pPos.x + cos((pAngle - sensorAnguloAbertura) * DEG2RAD) * sensorAlcanceLados,
                pPos.y + sin((pAngle - sensorAnguloAbertura) * DEG2RAD) * sensorAlcanceLados
            };

            Vector2 pDir =
            {
                pPos.x + cos((pAngle + sensorAnguloAbertura) * DEG2RAD) * sensorAlcanceLados,
                pPos.y + sin((pAngle + sensorAnguloAbertura) * DEG2RAD) * sensorAlcanceLados
            };

            // 3. LEITURA DOS SENSORES
            bool bateuFrente = ehParede(&game, pFrente.x, pFrente.y);
            bool bateuEsq    = ehParede(&game, pEsq.x, pEsq.y);
            bool bateuDir    = ehParede(&game, pDir.x, pDir.y);

            // 4. TOMADA DE DECISÃO
            float giroInimigo = 0.0f;
            float aceleracaoAlvo = ACELERACAO_PLAYER * 1.3f;

            // Se bateu na frente E a velocidade está muito baixa (< 1.0), significa que travou.
            if (bateuFrente && game.inimigo.speed < 1.0f && game.inimigo.speed > -2.0f)
            {
                game.inimigo.speed += ACELERACAO_PLAYER;
            }
            else if (bateuFrente)
            {
                // Se bater de frente:
                if (bateuEsq)
                {
                    giroInimigo = VELO_ROT_PLAYER; // Bloqueado na Esquerda -> Vira Direita
                }
                else if (bateuDir)
                {
                    giroInimigo = -VELO_ROT_PLAYER; // Bloqueado na Direita -> Vira Esquerda
                }
                else
                {
                    // Se bloqueado SÓ na frente (corredor T ou fim de reta):
                    // PADRÃO: Virar para ESQUERDA (-), pois a pista é anti-horária.
                    giroInimigo = -VELO_ROT_PLAYER;
                }

                // Freia mais forte para conseguir fazer a curva
                game.inimigo.speed -= FREIO_PLAYER * 2.0f * deltaT;
            }
            else
            {
                // Ajustes finos para manter o carro no meio da pista
                if (bateuEsq) giroInimigo = VELO_ROT_PLAYER * 0.6;      // Afasta levemente da parede esq
                else if (bateuDir) giroInimigo = -VELO_ROT_PLAYER * 0.6;// Afasta levemente da parede dir

                // Acelera se o caminho estiver livre
                if (game.inimigo.speed < 11.0)
                {
                    game.inimigo.speed += aceleracaoAlvo * deltaT * 10.0;
                }
            }

            // Aplica Física
            game.inimigo.angle += giroInimigo * deltaT;

            float inimigoDx = cos(game.inimigo.angle * DEG2RAD) * game.inimigo.speed * deltaT;
            float inimigoDy = sin(game.inimigo.angle * DEG2RAD) * game.inimigo.speed * deltaT;

            float nextX = game.inimigo.position.x + inimigoDx;
            float nextY = game.inimigo.position.y + inimigoDy;

            // Colisão Real
            if(!ehParede(&game, nextX, game.inimigo.position.y)) game.inimigo.position.x = nextX;
            else game.inimigo.speed = 0; // Quica levemente para trás se bater feio

            if(!ehParede(&game, game.inimigo.position.x, nextY)) game.inimigo.position.y = nextY;
            else game.inimigo.speed = 0;

            ///colisão carro x carro
            //se a distancia entre o centro do carro player e o centro do carro inimigo for menor que o tamanho deles, houve batida.

            //Calcular a distância entre os centros dos dois carros (Pitágoras)
            float distX = game.player.position.x - game.inimigo.position.x;
            float distY = game.player.position.y - game.inimigo.position.y;
            float distancia = sqrt(distX * distX + distY * distY);

            // Definir a distância mínima para considerar colisão
            // Como o carro tem tamanho aproximado de 1.5 blocos, 1.2 é um bom valor de contato
            float distanciaMinima = 0.9;

            if (distancia < distanciaMinima)
            {
                //HOUVE COLISÃO
                //Efeito Sonoro/Visual
                PlaySound(fxColisao);

                // Física de Rebote
                // Inverte as velocidades e reduz um pouco (perda de energia)
                // Se o player bater forte, ele recua. Se o inimigo bater, ele recua.
                game.player.speed  *= -0.1;
                game.inimigo.speed *= -0.1;

                //Lógica de "Desgrudar" (Repulsão)
                // Isso evita que um carro fique "preso" dentro do outro sprite
                float overlap = distanciaMinima - distancia; // Quanto eles entraram um no outro

                // Normaliza o vetor de colisão (transforma em direção de 0 a 1)
                float dx = distX / distancia;
                float dy = distY / distancia;

                // Empurra o player para um lado e o inimigo para o outro (metade do overlap para cada)
                game.player.position.x  += dx * overlap * 0.5;
                game.player.position.y  += dy * overlap * 0.5;

                game.inimigo.position.x -= dx * overlap * 0.5;
                game.inimigo.position.y -= dy * overlap * 0.5;
            }

            ///colisao de projeteis e bombas.
            //arma
            for(int i = 0; i < MAX_PROJE; i++)
            {
                if (game.projeteis[i].ativo)
                {
                    ///Colisão com INIMIGO (Só se o dono NÃO for o inimigo
                    if (game.projeteis[i].donoTiro != 2)
                    {
                        float dx = game.projeteis[i].position.x - game.inimigo.position.x;
                        float dy = game.projeteis[i].position.y - game.inimigo.position.y;
                        if (sqrt(dx*dx + dy*dy) < 1.2f) // Distância de impacto
                        {
                            game.projeteis[i].ativo = false; // Tiro some
                            PlaySound(fxColisao);
                            if (game.inimigo.escudoTime > 0) game.inimigo.escudoTime = 0; // Quebra escudo
                            else
                            {
                                game.inimigo.health -= 50;
                                game.inimigo.speed = 0; // Para o carro
                            }
                        }
                    }

                    ///Colisão com PLAYER (Só se o dono NÃO for o player)
                    if (game.projeteis[i].donoTiro != 1)
                    {
                        float dx = game.projeteis[i].position.x - game.player.position.x;
                        float dy = game.projeteis[i].position.y - game.player.position.y;
                        if (sqrt(dx*dx + dy*dy) < 1.2f)
                        {
                            game.projeteis[i].ativo = false;
                            PlaySound(fxColisao);
                            if (game.player.escudoTime > 0) game.player.escudoTime = 0;
                            else
                            {
                                game.player.health -= 50;
                                game.player.speed = 0;
                            }
                        }
                    }
                }
            }

            //BOMBAS
            for(int i = 0; i < MAX_BOMBAS; i++)
            {
                if (game.bombas[i].active)
                {
                    // Distâncias
                    float dxInim = game.bombas[i].position.x - game.inimigo.position.x;
                    float dyInim = game.bombas[i].position.y - game.inimigo.position.y;
                    float distInim = sqrt(dxInim*dxInim + dyInim*dyInim);

                    float dxPlay = game.bombas[i].position.x - game.player.position.x;
                    float dyPlay = game.bombas[i].position.y - game.player.position.y;
                    float distPlay = sqrt(dxPlay*dxPlay + dyPlay*dyPlay);

                    // Inimigo pisou (Bomba explode se ele NÃO for o dono OU se ele já se afastou dela)
                    // Simplificação: Bomba explode em qualquer um, mas nasce longe o suficiente pra não matar na hora
                    if (distInim < 1.0f && game.bombas[i].donoBomba != 2)
                    {
                        game.bombas[i].active = false;
                        PlaySound(fxExplosao);
                        if (game.inimigo.escudoTime > 0) game.inimigo.escudoTime = 0;
                        else
                        {
                            game.inimigo.health -= 50;
                            game.inimigo.speed = 0;
                        }
                    }
                    // Player pisou
                    else if (distPlay < 1.0f && game.bombas[i].donoBomba != 1)
                    {
                        game.bombas[i].active = false;
                        PlaySound(fxExplosao);
                        if (game.player.escudoTime > 0) game.player.escudoTime = 0;
                        else
                        {
                            game.player.health -= 50;
                            game.player.speed = 0;
                        }
                    }
                }
            }


            ///decisao do inimigo para usar os itens do inventario:
            if(game.inimigo.inventario != ITEM_VAZIO)
            {
                game.inimigo.itemUseTimer -= deltaT;
                if(game.inimigo.itemUseTimer <= 0)
                {
                    switch (game.inimigo.inventario)
                    {
                    case ITEM_ARMA:
                        for(int i = 0; i<MAX_PROJE; i++)
                        {
                            if(!game.projeteis[i].ativo)
                            {
                                game.projeteis[i].ativo = true;
                                game.projeteis[i].position = game.inimigo.position;
                                game.projeteis[i].angle = game.inimigo.angle;
                                game.projeteis[i].donoTiro = 2;//inimigo eh o dono do tiro
                                break;
                            }
                        }
                        break;
                    case ITEM_VELOCIDADE:
                        game.inimigo.boostTime = BOOST_TEMPO;
                        break;
                    case ITEM_ESCUDO:
                        game.inimigo.escudoTime = ESCUDO_TEMPO;
                        break;
                    case ITEM_BOMBA:
                        for(int i =0; i<MAX_BOMBAS; i++)
                        {
                            if(!game.bombas[i].active)
                            {
                                game.bombas[i].active = true;
                                game.bombas[i].position = game.inimigo.position;
                                game.bombas[i].donoBomba = 2;
                                break;
                            }
                        }
                        break;
                    }
                    game.inimigo.inventario = ITEM_VAZIO;
                }
            }
            ///verificação de condição de vitoria da linha de chegada:
            if(game.player.laps >3 || game.inimigo.health <= 0)
            {
                vencedor = 1;
                telaAtual = TELA_FINAL;
            }
            else if(game.inimigo.laps >3 || game.player.health <= 0)
            {
                vencedor = 2;
                telaAtual = TELA_FINAL;
            }

        }
        break;

        case TELA_FINAL:
        {
            if(IsKeyPressed(KEY_ENTER))
            {
                //resetarJogo(&game);
                telaAtual = TELA_MENU;
            }
        }
        break;

        }

        BeginDrawing();
        ClearBackground(DARKGRAY);

      if(telaAtual == TELA_MENU)
        {

            DrawText("Rock N Roll Racing", screenWidth/2 - MeasureText("Rock N Roll Racing", 40)/2, screenHeight/2 - 160, 40, YELLOW);


            DrawText("Escolha a pista:", screenWidth/2 - MeasureText("Escolha a pista:", 20)/2, screenHeight/2 - 70, 20, WHITE);

            DrawText("[1] Pista 1 (Facil)", screenWidth/2 - MeasureText("[1] Pista 1 (Facil)", 20)/2, screenHeight/2 - 30, 20, LIGHTGRAY);

            DrawText("[2] Pista 2 (Dificil)", screenWidth/2 - MeasureText("[2] Pista 2 (Dificil)", 20)/2, screenHeight/2, 20, LIGHTGRAY);

            DrawText("[3] Pista 3 (Professora)", screenWidth/2 - MeasureText("[3] Pista 3 (Professora)", 20)/2, screenHeight/2 + 30, 20, LIGHTGRAY);

            DrawText("[C] Carregar Jogo", screenWidth/2 - MeasureText("[C] Carregar Jogo", 20)/2, screenHeight/2 + 60, 20, LIGHTGRAY);
            DrawText("[S] Salvar Jogo", screenWidth/2 - MeasureText("[S] Salvar Jogo", 20)/2, screenHeight/2 + 90, 20, LIGHTGRAY);
            DrawText("[Q] Sair", screenWidth/2 - MeasureText("[Q] Sair", 20)/2, screenHeight/2 + 120, 20, LIGHTGRAY);
        }

        else if(telaAtual == TELA_CONTAGEM)
        {
            for (int y = 0; y < MAP_HEIGHT; y++)
            {
                for (int x = 0; x < MAP_WIDTH; x++)
                {
                    char tile = game.map[y][x];
                    Color cor = (tile == 'p' || tile == 'P') ? BROWN : ((tile == 'L' || tile == 'l') ? WHITE : LIGHTGRAY);
                    DrawRectangle(x * tileWidth, y * tileHeight, tileWidth + 1, tileHeight + 1, cor);
                }
            }
            // Desenha Player (Parado)
            DrawRectanglePro((Rectangle)
            {
                game.player.position.x * tileWidth, game.player.position.y * tileHeight, CARCOMP, CARLARG
            }, (Vector2)
            {
                CARCOMP/2, CARLARG/2
            }, game.player.angle, BLACK);
            // Desenha Inimigo (Parado)
            DrawRectanglePro((Rectangle)
            {
                game.inimigo.position.x * tileWidth, game.inimigo.position.y * tileHeight, CARCOMP, CARLARG
            }, (Vector2)
            {
                CARCOMP/2, CARLARG/2
            }, game.inimigo.angle, RED);

            // Desenha o Número Gigante na frente
            int numero = (int)game.timerContagem;

            if (numero > 0)
            {
                const char* texto = TextFormat("%d", numero);
                int larguraTexto = MeasureText(texto, 100);
                DrawText(texto, screenWidth/2 - larguraTexto/2, screenHeight/2 - 50, 100, YELLOW);
            }
            else
            {
                int larguraTexto = MeasureText("GO!", 100);
                DrawText("GO!", screenWidth/2 - larguraTexto/2, screenHeight/2 - 50, 100, GREEN);
            }
        }

        else if(telaAtual == TELA_JOGO)
        {
            ///Desenhando o mapa
            for (int y = 0; y < MAP_HEIGHT; y++)
            {
                for (int x = 0; x < MAP_WIDTH; x++)
                {
                    char tile = game.map[y][x];
                    float pixelX = x * tileWidth;
                    float pixelY = y * tileHeight;
                    Color cor;

                    if (tile == 'p' || tile == 'P') cor = BROWN;
                    else if (tile == 'L' || tile == 'l') cor = WHITE;
                    else cor = LIGHTGRAY;

                    DrawRectangle(pixelX, pixelY, tileWidth + 1, tileHeight + 1, cor);
                }
            }
            ///desenhando caixas de itens

            for(int i=0; i<QTDCAIXAS; i++)
            {
                if(game.caixas[i].active)
                {
                    float pixelX = game.caixas[i].position.x * tileWidth;
                    float pixelY = game.caixas[i].position.y * tileHeight;
                    float caixaTamanho = tileWidth; //pegar o menor valor para ser o lado do quadrado

                    Rectangle boxRect = {pixelX, pixelY, caixaTamanho, caixaTamanho};
                    Vector2 boxOrigin = {caixaTamanho / 2.0, caixaTamanho / 2.0};

                    DrawRectanglePro(boxRect, boxOrigin, (float)GetTime()*90.0, YELLOW);
                    DrawText("?", pixelX - (MeasureText("?", 20) / 2.0), pixelY - 10, 20, BLACK);
                }
            }

            ///desenhando o projetil
            for(int i =0; i<MAX_PROJE; i++)
            {
                if(game.projeteis[i].ativo)
                {
                    float pixelX = game.projeteis[i].position.x * tileWidth;
                    float pixelY = game.projeteis[i].position.y * tileHeight;

                    DrawCircle(pixelX, pixelY, tileWidth / 3.0, ORANGE);
                }
            }
            ///desenhando a bomba:
            for(int i =0; i<MAX_BOMBAS; i++)
            {
                if(game.bombas[i].active)
                {
                    Vector2 bombPixelPos =
                    {
                        game.bombas[i].position.x * tileWidth,
                        game.bombas[i].position.y * tileHeight
                    };
                    DrawCircleV(bombPixelPos, tileWidth / 1.3, BLACK);
                    DrawCircleV(bombPixelPos, tileWidth / 2.3, RED);
                }
            }

            Rectangle sourceP = { 0.0f, 0.0f, (float)textPlayer.width, (float)textPlayer.height };

            //Define onde vai desenhar na tela e o tamanho final
            Rectangle destP =
            {
                game.player.position.x * tileWidth,
                game.player.position.y * tileHeight,
                CARCOMP,
                CARLARG
            };

            //Define o ponto de rotação (centro do carro)
            Vector2 originP = { CARCOMP / 2.0f, CARLARG / 2.0f };

            //(Se tiver boost, fica esverdeado, senão cor normal BRANCA)
            Color corP = (game.player.boostTime > 0) ? GREEN : WHITE;

            //Desenha
            DrawTexturePro(textPlayer, sourceP, destP, originP, game.player.angle, corP);

            // (Mantém o desenho do escudo por cima)
            if(game.player.escudoTime > 0)
                DrawCircleV((Vector2)
            {
                destP.x, destP.y
            }, CARCOMP*0.7, (Color)
            {
                0,0,255,100
            });



            /// DESENHO DO INIMIGO (COM TEXTURA)


            Rectangle sourceI = { 0.0f, 0.0f, (float)textInimigo.width, (float)textInimigo.height };
            Rectangle destI =
            {
                game.inimigo.position.x * tileWidth,
                game.inimigo.position.y * tileHeight,
                CARCOMP,
                CARLARG
            };
            Vector2 originI = { CARCOMP / 2.0f, CARLARG / 2.0f };

            // Se tiver boost, fica alaranjado
            Color corI = (game.inimigo.boostTime > 0) ? ORANGE : WHITE;

            DrawTexturePro(textInimigo, sourceI, destI, originI, game.inimigo.angle, corI);

            if(game.inimigo.escudoTime > 0)
                DrawCircleV((Vector2)
            {
                destI.x, destI.y
            }, CARCOMP*0.7, (Color)
            {
                0,0,255,100
            });

            ///Hud (interface de vida, voltas e inventário) do player
            DrawRectangle(0, mapAreaHeight, screenWidth, hudHeight, DARKGRAY);
            const char *vidaText = TextFormat("Vida: %d", game.player.health); //TextFormat para textos dinâmicos
            const char *voltasText = TextFormat("Voltas: %d/3", game.player.laps);


            int vidaWidth = MeasureText(vidaText, 20); //função para medir a largura exata
            int voltasWidth = MeasureText(voltasText, 20);

            int vidaX = (screenWidth / 3) - (vidaWidth / 2); //calcula certinho a posição do texto de Vida e voltas e coloca no centro.
            int voltasX = (screenWidth * 2/3) - (voltasWidth / 2);


            ///slot de inventario:
            float tamanhoSlot = 35.0;
            float slotX = (screenWidth / 2.0) - (tamanhoSlot / 2.0); //centralizar
            float slotY = mapAreaHeight + (hudHeight / 2.0) - (tamanhoSlot / 2.0); // verticalemente

            DrawRectangleLines(slotX, slotY, tamanhoSlot, tamanhoSlot, WHITE);
            ///caixas
            const char *itemText = "";
            Color itemColor = BLACK;

            switch(game.player.inventario)
            {
            case ITEM_ARMA:
                itemText = "A";
                itemColor = RED;
                break;
            case ITEM_ESCUDO:
                itemText = "E";
                itemColor = BLUE;
                break;
            case ITEM_BOMBA:
                itemText = "B";
                itemColor = ORANGE;
                break;
            case ITEM_VELOCIDADE:
                itemText = "V";
                itemColor = GREEN;
                break;
            case ITEM_VAZIO:
            default:
                itemText = "";
                break;
            }

            if(game.player.inventario != ITEM_VAZIO)
            {
                int textWidth = MeasureText(itemText, 20);
                DrawText(itemText, slotX + (tamanhoSlot / 2.0) - (textWidth / 2.0), slotY + 8.0, 20, itemColor);

            }

            DrawText(vidaText, vidaX, mapAreaHeight + 15, 20, WHITE);
            DrawText(voltasText, voltasX, mapAreaHeight + 15, 20, WHITE);
            const char *inimigoVoltasText = TextFormat(("Inimigo: %d/3"), game.inimigo.laps);
            int larguraTextoPlayer = MeasureText(voltasText, 20);
            DrawText(inimigoVoltasText, voltasX + larguraTextoPlayer + 10, mapAreaHeight + 15, 20, RED);

            ///HUD do inimigo:
            const char *inimigoVidaText = TextFormat("Inimigo: %d", game.inimigo.health);

            // Configurações Visuais
            float marginEsquerda = 5.0;      // Distância da parede esquerda
            float marginBaixo = -40.0;         // Distância da barra cinza de baixo
            float tamanhoQuadrado = 30.0;     // Tamanho do slot
            float espacoEntreTextoEBox = 10.0;// Espaço entre a palavra "Inimigo: 100" e o quadrado
            int fontSize = 20;

            // --- Cálculos de Posição ---

            // 1. Altura (Y):
            // Pega a altura da área do mapa, sobe o tamanho do quadrado e sobe a margem.
            // O texto vai se alinhar a isso.
            float baseY = mapAreaHeight - tamanhoQuadrado - marginBaixo;

            // 2. Largura (X):
            // Mede quanto o texto ocupa em pixels para saber onde desenhar o quadrado depois
            int larguraTexto = MeasureText(inimigoVidaText, fontSize);

            float textoX = marginEsquerda;
            float quadradoX = marginEsquerda + larguraTexto + espacoEntreTextoEBox;

            // Desenha o Texto (o "+ 5" serve para centralizar verticalmente o texto em relação ao quadrado)
            DrawText(inimigoVidaText, (int)textoX, (int)baseY + 5, fontSize, RED);

            // Desenha o Quadrado ao lado do texto
            DrawRectangleLines((int)quadradoX, (int)baseY, (int)tamanhoQuadrado, (int)tamanhoQuadrado, WHITE);


            //logica para aparecer os itens, que nem o player
            const char *inimigoItemText = "";
            Color inimigoItemColor = BLACK;

            switch (game.inimigo.inventario)
            {
            case ITEM_ARMA:
                inimigoItemText = "A";
                inimigoItemColor = RED;
                break;
            case ITEM_ESCUDO:
                inimigoItemText = "E";
                inimigoItemColor = BLUE;
                break;
            case ITEM_BOMBA:
                inimigoItemText = "B";
                inimigoItemColor = ORANGE;
                break;
            case ITEM_VELOCIDADE:
                inimigoItemText = "V";
                inimigoItemColor = GREEN;
                break;
            default:
                inimigoItemText = "";
                break;
            }

            if(game.inimigo.inventario != ITEM_VAZIO)
            {
                int larguraLetraItem = MeasureText(inimigoItemText, fontSize);
                // Centraliza a letra no meio do quadrado calculado acima
                DrawText(inimigoItemText,
                         (int)(quadradoX + (tamanhoQuadrado/2) - (larguraLetraItem/2)),
                         (int)(baseY + 5),
                         fontSize,
                         inimigoItemColor);
            }
            if(game.timerContagem >0)
            {
                DrawText("GO!", screenWidth/2 - MeasureText("GO!", 100)/2, screenHeight/2 - 50, 100, GREEN);
            }
        }
        else if(telaAtual == TELA_FINAL)
        {
            ClearBackground(BLACK);
            if(vencedor == 1)
            {
                const char* texto = "VOCE VENCEU!";
                int tamanhoTexto = MeasureText(texto, 40);
                DrawText(texto, screenWidth/2 - tamanhoTexto/2, screenHeight/2 -50, 40, GREEN);
            }
            else
            {
                const char *texto2 = "GAME OVER";
                int tamanhoTexto2 = MeasureText(texto2, 40);
                DrawText(texto2, screenWidth/2 - tamanhoTexto2/2, screenHeight/2 - 50, 40, RED);
            }
            const char* textoVoltar = "Pressione ENTER para voltar";
            int tamanhoVoltar = MeasureText(textoVoltar, 20);
            DrawText(textoVoltar, screenWidth/2 - tamanhoVoltar/2, screenHeight/2 + 50, 20, GRAY);
        }

        EndDrawing();
    }
    UnloadTexture(textPlayer);
    UnloadTexture(textInimigo);
    UnloadMusicStream(musicaFundo);
    UnloadSound(fxTiro);
    UnloadSound(fxExplosao);
    UnloadSound(fxCaixa);
    UnloadSound(fxColisao);
    UnloadSound(fxPower);
    UnloadSound(fxEscudo);
    UnloadSound(fxBotarBomba);
    CloseAudioDevice();

    CloseWindow();
    return 0;
}

