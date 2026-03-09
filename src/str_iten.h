#ifndef str_iten
#define str_iten

typedef struct
{
    Vector2 position;
    bool active;
} CAIXADEITEM;

typedef struct
{
    Vector2 position;
    float angle;
    bool ativo;
    int donoTiro; //1 = player, 2= inimigo
} PROJETIL;

typedef struct
{
    Vector2 position;
    bool active;
    int donoBomba; //1 = player, 2= inimigo
} BOMB;



#endif // str_iten
