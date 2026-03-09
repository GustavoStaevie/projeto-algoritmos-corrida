#ifndef carregarjogo
#define carregarjogo


int carregarJogo(GAME *game, const char *arquivo)
{
    FILE *arq = fopen(arquivo, "rb");
    if(arq != NULL)
    {
        fread(game, sizeof(GAME), 1, arq);
        fclose(arq);
        printf("Jogo carregado!\n");
        return 1; // Sucesso
    }
    printf("Erro ao carregar o jogo (arquivo nao existe).\n");
    return 0; // Falha
}




#endif // carregarjogo
