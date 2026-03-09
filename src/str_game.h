#ifndef str_game
#define str_game

typedef struct
{
    CAR player; //carro do jogador
    CAR inimigo;

    char map[MAP_HEIGHT][MAP_WIDTH];
    //int laps;
    //bool playerTravaDaLc; //uma espécie de trava quando o jogador atravessar a linha de chegada.

    CAIXADEITEM caixas[QTDCAIXAS];
    PROJETIL projeteis[MAX_PROJE];
    BOMB bombas[MAX_BOMBAS];

    float timerContagem;

    //aqui ficarão as texturas
} GAME;



#endif // str_game
