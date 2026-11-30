#ifndef MAPA_H_
#define MAPA_H_

#include <raylib.h>
#include <stdbool.h>

#define TILE         32
#define SALA_COLS    30
#define SALA_LINHAS  14
#define NUM_SALAS    7
#define SALA_BOSS    6
#define HUD_ALTURA   112

#define MAX_PORTAS   8
#define MAX_CAIXAS   4

typedef enum {
    CHAO = 0,
    PAREDE = 1,
    PORTA_FECHADA = 2,
    PORTA_ABERTA = 3,
    ESPADA = 4,
    ESCUDO = 5,
    PLACA = 6
} TileType;

typedef enum { COND_NENHUMA, COND_INIMIGOS, COND_PUZZLE } CondicaoPorta;
typedef enum { ITEM_NENHUM, ITEM_ESPADA, ITEM_ESCUDO } TipoItem;

typedef struct {
    int tx, ty;
    int destSala;
    int spawnTx, spawnTy;
    CondicaoPorta cond;
    bool aberta;
} Porta;

typedef struct {
    TipoItem tipo;
    Vector2 pos;
    bool ativo;
} Item;

typedef struct {
    int tx, ty;
    int initTx, initTy;
} Caixa;

typedef struct {
    char nome[40];
    int tiles[SALA_LINHAS][SALA_COLS];
    Porta portas[MAX_PORTAS];
    int numPortas;
    Item item;
    Caixa caixas[MAX_CAIXAS];
    int numCaixas;
    bool puzzleResolvido;
} Sala;

static inline Vector2 TileCentro(int tx, int ty) {
    return (Vector2){ tx * TILE + TILE / 2.0f, ty * TILE + TILE / 2.0f };
}

void SalasInit(Sala salas[NUM_SALAS]);
void SalaDesenha(const Sala *s);

bool TileSolido(const Sala *s, int col, int lin);
bool ParedeColide(const Sala *s, Rectangle hitbox);
bool SalaColide(const Sala *s, Rectangle hitbox);

Caixa *CaixaEm(Sala *s, Rectangle hitbox);
void CaixaEmpurra(Sala *s, Caixa *c, int dx, int dy);
void CaixasUpdate(Sala *s, float dt);
void CaixasReset(Sala *s, int salaIdx);
void PuzzleUpdate(Sala *s);

#endif