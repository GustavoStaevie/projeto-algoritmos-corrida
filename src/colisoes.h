#ifndef colisoes
#define colisoes

///função para colisoes
bool ehParede(GAME *game, float X, float Y)
{
    int mapX = (int)X;
    int mapY = (int)Y;

    //checagem nos limites de borda do mapa
    if(X < 0 || X >= MAP_WIDTH || Y < 0 || Y >= MAP_HEIGHT)
    {
        return true;
    }

    //checagem dentro do mapa
    char tile = game->map[mapY][mapX];
    if(tile =='p' || tile =='P')
    {
        return true; //retorna sim para uma parede
    }
    return false; // se nao for nenhuma das verificações anteriores é a linha de chegada.
}

#endif // colisoes
