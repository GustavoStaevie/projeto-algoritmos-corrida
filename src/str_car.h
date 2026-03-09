#ifndef str_car
#define str_car

typedef struct
{
    Vector2 position;
    float speed; //Velocidade atual do carro
    float angle; //ângulos de rotação
    int health; //vida vai começar com valor inteiro 100
    int inventario;
    float boostTime;
    float escudoTime;
    float itemUseTimer;
    int laps;
    bool travaLC;

} CAR;




#endif // str_car
