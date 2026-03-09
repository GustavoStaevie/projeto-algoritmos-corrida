#ifndef carregar_mapa
#define carregar_mapa

void carregarMapa(GAME *game, const char *fileName)
{
    FILE *file = fopen(fileName, "r"); //r de read

    if (file == NULL)
    {
        printf("Nao foi possivel abrir o mapa. \n");
        return;
    }
    printf("Mapa %s carregado com sucesso.\n", fileName);

    // Loop pelas linhas (y)
    for(int y = 0; y < MAP_HEIGHT; y++)
    {

        // Loop pelas colunas (x)
        int x = 0;
        while(x < MAP_WIDTH)
        {
            char c = fgetc(file); // Lê um caractere

            // Caso 1: Fim do arquivo
            if (c == EOF)
            {
                // Se o arquivo acabar, preenche o resto do mapa com espaços
                while(y < MAP_HEIGHT)
                {
                    while(x < MAP_WIDTH)
                    {
                        game->map[y][x] = ' ';
                        x++;
                    }
                    x = 0;
                    y++;
                }
                fclose(file); // Fecha o arquivo
                return;       // Sai da função
            }

            // Caso 2: Fim da linha (linha curta)
            if (c == '\n')
            {
                // Se a linha acabar antes de 80 colunas,
                // preenche o resto da linha com espaços
                while(x < MAP_WIDTH)
                {
                    game->map[y][x] = ' ';
                    x++;
                }
                // Quebra o loop 'while(x < MAP_WIDTH)' e vai para a proxima linha 'y'
                break;
            }

            // Caso 3: Caractere normal
            // É um caractere normal, salva ele
            if(c != '\r')
            {
                game->map[y][x] = c;

                if(c == 'j')
                {
                    game->player.position.x = (float)x + 0.5;
                    game->player.position.y = (float)y + 0.5;
                    game->map[y][x] = ' ';//limpa o marcador
                }
                else if (c == 'i')
                {
                    game->inimigo.position.x = (float)x + 0.5;
                    game->inimigo.position.y = (float)y + 0.5;
                    game->map[y][x] = ' ';//limpa o marcador
                }

                // Incrementa o 'x' para ler o proximo caractere
                x++;
            }


        } // Fim do 'while(x < MAP_WIDTH)'

        // Se o loop 'while' terminou por 'x' chegar a 80 (ou seja, uma linha longa)
        // precisamos "limpar" o buffer, lendo e descartando o resto
        // dos caracteres até a próxima quebra de linha.
        if (x == MAP_WIDTH)
        {
            char extra = 0;
            // Lê e descarta caracteres até encontrar um '\n' ou o fim do arquivo
            while(extra != '\n' && extra != EOF)
            {
                extra = fgetc(file);
                if (extra == EOF) break;
            }
        }
    } // Fim do 'for(y < MAP_HEIGHT)'

    fclose(file); // Fecha o arquivo
}




#endif // carregar_mapa
