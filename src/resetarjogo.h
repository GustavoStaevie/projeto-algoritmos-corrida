#ifndef resetarjogo
#define resetarjogo

void resetarJogo(GAME *game, int numeroMapa)
{
    // Zera tudo
    *game = (GAME)
    {
        0
    };

    // Configura Player
    game->player.health = 100;
    game->player.angle = 360.0;
    game->player.inventario = ITEM_VAZIO;

    // Configura Inimigo
    game->inimigo.health = 100;
    game->inimigo.angle = 360.0;
    game->inimigo.inventario = ITEM_VAZIO;

    // Carrega Mapa
    //carregarMapa(game, "pista1.txt");

    game->timerContagem = 4.0;

    //escolha do mapa:
    if(numeroMapa == 1)
    {
        carregarMapa(game, "assets/pistas/pista1.txt");
    }
    else if(numeroMapa == 2)
    {
        carregarMapa(game, "assets/pistas/pista2.txt");
    }
    else
    {
        carregarMapa(game, "assets/pistas/pista3.txt");
    }

    // Spawna Caixas
    for(int i=0; i<QTDCAIXAS; i++)
    {
        SpawnCaixaDeItem(game, &game->caixas[i]);
    }

    // Garante que tiros comecem inativos
    for(int i=0; i<MAX_PROJE; i++) game->projeteis[i].ativo = false;
    for(int i=0; i<MAX_BOMBAS; i++) game->bombas[i].active = false;
}

#endif // resetarjogo
