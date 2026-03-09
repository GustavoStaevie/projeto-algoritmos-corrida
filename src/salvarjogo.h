#ifndef salvarjogo
#define salvarjogo

void salvarJogo(GAME *game, const char *arquivo)
{
    FILE *arq = fopen(arquivo, "wb");
    if(arq != NULL)
    {
        fwrite(game, sizeof(GAME), 1, arq);
        fclose(arq);
        printf("Jogo salvo com sucesso!\n");
    }
    else
    {
        printf("Erro ao salvar o jogo.\n");
    }
}

#endif // salvarjogo
