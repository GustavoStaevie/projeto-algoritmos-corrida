#ifndef spawncaixa
#define spawncaixa

void SpawnCaixaDeItem(GAME *game, CAIXADEITEM *caixa)
{
    int x, y;
    do
    {
        // coordenadas aleatórias dentro do mapa
        x = GetRandomValue(0, MAP_WIDTH -1);
        y = GetRandomValue(0, MAP_HEIGHT -1);
    }
    while (game->map[y][x] != ' ');

    //daí define a posição da caixa
    caixa->position.x = (float)x + 0.5;
    caixa->position.y = (float)y + 0.5;
    caixa->active = true;
}

#endif // spawncaixa
