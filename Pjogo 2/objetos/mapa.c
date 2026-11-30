#include "mapa.h"
#include <stdio.h>
#include <string.h>

static const int modelos[NUM_SALAS][SALA_LINHAS][SALA_COLS] = {
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {1,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    }
};

static void AddPorta(Sala *s, int tx, int ty, int dest, int stx, int sty, CondicaoPorta cond, bool aberta) {
    if (s->numPortas >= MAX_PORTAS) return;
    s->portas[s->numPortas++] = (Porta){ tx, ty, dest, stx, sty, cond, aberta };
}

static void AddCaixa(Sala *s, int tx, int ty) {
    if (s->numCaixas >= MAX_CAIXAS) return;
    s->caixas[s->numCaixas++] = (Caixa){ tx, ty, tx, ty };
}

void SalasInit(Sala salas[NUM_SALAS]) {
    memset(salas, 0, sizeof(Sala) * NUM_SALAS);

    const char *nomes[NUM_SALAS] = {
        "Sala 1 - Entrada",
        "Sala 2 - Salao dos Esqueletos",
        "Sala 3 - Covil dos Morcegos",
        "Sala 4 - Camara Mista",
        "Sala 5 - Salao do Puzzle",
        "Sala 6 - Camara do Escudo",
        "Covil do Dragao"
    };

    for (int i = 0; i < NUM_SALAS; i++) {
        snprintf(salas[i].nome, sizeof(salas[i].nome), "%s", nomes[i]);
        for (int y = 0; y < SALA_LINHAS; y++) {
            for (int x = 0; x < SALA_COLS; x++) {
                int t = modelos[i][y][x];
                if (t == ESPADA) {
                    salas[i].item = (Item){ ITEM_ESPADA, TileCentro(x, y), true };
                    t = CHAO;
                } else if (t == ESCUDO) {
                    salas[i].item = (Item){ ITEM_ESCUDO, (Vector2){ SALA_COLS * TILE / 2.0f, SALA_LINHAS * TILE / 2.0f }, true };
                    t = CHAO;
                }
                salas[i].tiles[y][x] = t;
            }
        }
    }

    // Sala 0 (Sala 1): porta abre apos eliminar o esqueleto na frente dela
    AddPorta(&salas[0], 29, 6, 1, 1, 6, COND_INIMIGOS, false);
    AddPorta(&salas[0], 29, 7, 1, 1, 7, COND_INIMIGOS, false);

    // Sala 1 (Sala 2): portas abrem apos eliminar os 3 esqueletos
    AddPorta(&salas[1], 0, 6, 0, 28, 6, COND_INIMIGOS, false);
    AddPorta(&salas[1], 0, 7, 0, 28, 7, COND_INIMIGOS, false);
    AddPorta(&salas[1], 13, 0, 2, 13, 12, COND_INIMIGOS, false);
    AddPorta(&salas[1], 14, 0, 2, 14, 12, COND_INIMIGOS, false);

    // Sala 2 (Sala 3): portas abrem apos eliminar os 3 morcegos
    AddPorta(&salas[2], 13, 13, 1, 13, 1, COND_INIMIGOS, false);
    AddPorta(&salas[2], 14, 13, 1, 14, 1, COND_INIMIGOS, false);
    AddPorta(&salas[2], 29, 6, 3, 1, 6, COND_INIMIGOS, false);
    AddPorta(&salas[2], 29, 7, 3, 1, 7, COND_INIMIGOS, false);

    // Sala 3 (Sala 4): portas abrem apos eliminar 2 morcegos + 2 esqueletos
    AddPorta(&salas[3], 0, 6, 2, 28, 6, COND_INIMIGOS, false);
    AddPorta(&salas[3], 0, 7, 2, 28, 7, COND_INIMIGOS, false);
    AddPorta(&salas[3], 29, 6, 4, 1, 6, COND_INIMIGOS, false);
    AddPorta(&salas[3], 29, 7, 4, 1, 7, COND_INIMIGOS, false);

    // Sala 4 (Sala 5 - Puzzle)
    AddPorta(&salas[4], 0, 6, 3, 28, 6, COND_NENHUMA, true);
    AddPorta(&salas[4], 0, 7, 3, 28, 7, COND_NENHUMA, true);
    AddPorta(&salas[4], 13, 0, 6, 14, 12, COND_NENHUMA, true);
    AddPorta(&salas[4], 14, 0, 6, 15, 12, COND_NENHUMA, true);
    AddPorta(&salas[4], 29, 6, 5, 1, 6, COND_PUZZLE, false);
    AddPorta(&salas[4], 29, 7, 5, 1, 7, COND_PUZZLE, false);

    salas[4].tiles[4][10] = PLACA;
    salas[4].tiles[9][19] = PLACA;
    AddCaixa(&salas[4], 10, 6);
    AddCaixa(&salas[4], 19, 7);

    // Sala 5 (Sala do Escudo)
    AddPorta(&salas[5], 0, 6, 4, 28, 6, COND_NENHUMA, true);
    AddPorta(&salas[5], 0, 7, 4, 28, 7, COND_NENHUMA, true);

    // Sala 6 (Sala do Dragao)
    AddPorta(&salas[6], 14, 13, 4, 13, 1, COND_NENHUMA, true);
    AddPorta(&salas[6], 15, 13, 4, 14, 1, COND_NENHUMA, true);
}

void SalaDesenha(const Sala *s) {
    // [SPRITES] Substituir os DrawRectangle abaixo pelas texturas dos tiles (chao, parede, placa)
    for (int y = 0; y < SALA_LINHAS; y++) {
        for (int x = 0; x < SALA_COLS; x++) {
            int posX = x * TILE;
            int posY = y * TILE;
            int tipo = s->tiles[y][x];

            if (tipo == CHAO) {
                DrawRectangle(posX, posY, TILE, TILE, BEIGE);
                DrawRectangleLines(posX, posY, TILE, TILE, Fade(BROWN, 0.15f));
            } else if (tipo == PAREDE) {
                DrawRectangle(posX, posY, TILE, TILE, DARKGRAY);
                DrawRectangleLines(posX, posY, TILE, TILE, BLACK);
            } else if (tipo == PLACA) {
                DrawRectangle(posX, posY, TILE, TILE, BEIGE);
                DrawRectangle(posX + 4, posY + 4, TILE - 8, TILE - 8, DARKPURPLE);
            } else {
                DrawRectangle(posX, posY, TILE, TILE, BEIGE);
            }
        }
    }

    // [SPRITES] Substituir pelos sprites de porta aberta e porta fechada
    for (int i = 0; i < s->numPortas; i++) {
        const Porta *p = &s->portas[i];
        Color c = p->aberta ? BLUE : BROWN;
        DrawRectangle(p->tx * TILE, p->ty * TILE, TILE, TILE, c);
        DrawRectangleLines(p->tx * TILE, p->ty * TILE, TILE, TILE, BLACK);
    }

    // [SPRITES] Substituir pelo sprite da caixa do puzzle (verde quando encaixada na placa)
    for (int i = 0; i < s->numCaixas; i++) {
        const Caixa *c = &s->caixas[i];
        bool naPlaca = (s->tiles[c->ty][c->tx] == PLACA);
        Color corCaixa = naPlaca ? LIME : (Color){ 160, 100, 40, 255 };
        DrawRectangle(c->tx * TILE + 2, c->ty * TILE + 2, TILE - 4, TILE - 4, corCaixa);
        DrawRectangleLines(c->tx * TILE + 2, c->ty * TILE + 2, TILE - 4, TILE - 4, BLACK);
    }

    // [SPRITES] Substituir pelos sprites dos coletaveis (espada e escudo no chao)
    if (s->item.ativo) {
        if (s->item.tipo == ITEM_ESPADA) {
            DrawRectangle((int)s->item.pos.x - 10, (int)s->item.pos.y - 2, 20, 4, LIGHTGRAY);
            DrawRectangle((int)s->item.pos.x - 4,  (int)s->item.pos.y - 6, 3, 12, GOLD);
            DrawRectangle((int)s->item.pos.x - 12, (int)s->item.pos.y - 2, 4, 4, BROWN);
        } else if (s->item.tipo == ITEM_ESCUDO) {
            DrawCircleV(s->item.pos, 12, SKYBLUE);
            DrawCircleLines((int)s->item.pos.x, (int)s->item.pos.y, 12, WHITE);
            DrawCircleV(s->item.pos, 5, BLUE);
        }
    }
}

bool TileSolido(const Sala *s, int col, int lin) {
    if (col < 0 || col >= SALA_COLS || lin < 0 || lin >= SALA_LINHAS) return true;

    for (int i = 0; i < s->numPortas; i++) {
        if (s->portas[i].tx == col && s->portas[i].ty == lin) {
            return !s->portas[i].aberta;
        }
    }

    int t = s->tiles[lin][col];
    return (t == PAREDE || t == PORTA_FECHADA);
}

bool ParedeColide(const Sala *s, Rectangle hitbox) {
    int colIni = (int)(hitbox.x / TILE);
    int colFim = (int)((hitbox.x + hitbox.width - 1) / TILE);
    int linIni = (int)(hitbox.y / TILE);
    int linFim = (int)((hitbox.y + hitbox.height - 1) / TILE);

    for (int y = linIni; y <= linFim; y++) {
        for (int x = colIni; x <= colFim; x++) {
            if (TileSolido(s, x, y)) return true;
        }
    }
    return false;
}

bool SalaColide(const Sala *s, Rectangle hitbox) {
    if (ParedeColide(s, hitbox)) return true;
    for (int i = 0; i < s->numCaixas; i++) {
        Rectangle rc = { s->caixas[i].tx * TILE, s->caixas[i].ty * TILE, TILE, TILE };
        if (CheckCollisionRecs(hitbox, rc)) return true;
    }
    return false;
}

Caixa *CaixaEm(Sala *s, Rectangle hitbox) {
    for (int i = 0; i < s->numCaixas; i++) {
        Rectangle rc = { s->caixas[i].tx * TILE, s->caixas[i].ty * TILE, TILE, TILE };
        if (CheckCollisionRecs(hitbox, rc)) return &s->caixas[i];
    }
    return NULL;
}

void CaixaEmpurra(Sala *s, Caixa *c, int dx, int dy) {
    if (s->puzzleResolvido) return;
    int nx = c->tx + dx;
    int ny = c->ty + dy;
    if (TileSolido(s, nx, ny)) return;

    for (int i = 0; i < s->numCaixas; i++) {
        if (&s->caixas[i] != c && s->caixas[i].tx == nx && s->caixas[i].ty == ny) return;
    }
    c->tx = nx;
    c->ty = ny;
}

void CaixasUpdate(Sala *s, float dt) {
    (void)s;
    (void)dt;
}

void CaixasReset(Sala *s, int salaIdx) {
    (void)salaIdx;
    for (int i = 0; i < s->numCaixas; i++) {
        s->caixas[i].tx = s->caixas[i].initTx;
        s->caixas[i].ty = s->caixas[i].initTy;
    }
}

void PuzzleUpdate(Sala *s) {
    if (s->numCaixas == 0 || s->puzzleResolvido) return;
    int cobertas = 0;
    for (int i = 0; i < s->numCaixas; i++) {
        if (s->tiles[s->caixas[i].ty][s->caixas[i].tx] == PLACA) {
            cobertas++;
        }
    }
    if (cobertas == s->numCaixas) {
        s->puzzleResolvido = true;
    }
}