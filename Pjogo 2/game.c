#include <stdio.h>
#include <string.h>
#include <raylib.h>
#include "objetos/mapa.h"
#include "objetos/player.h"
#include "objetos/inimigos.h"
#include "objetos/dragao.h"
#include "objetos/UI.h"

const int screenWidth  = SALA_COLS * TILE;
const int screenHeight = (SALA_LINHAS * TILE) + HUD_ALTURA;

typedef enum { JOGANDO, GAMEOVER, VITORIA } EstadoJogo;

static Sala       salas[NUM_SALAS];
static int        salaAtual;
static int        entradaTx, entradaTy;
static Player     jogador;
static EstadoJogo estado;
static Camera2D   camera;
static bool       fase2Avisada;

static char  mensagem[96];
static float mensagemTempo;

static void Mensagem(const char *txt, float tempo) {
    snprintf(mensagem, sizeof(mensagem), "%s", txt);
    mensagemTempo = tempo;
}

static void CarregaEntidades(void) {
    memset(inimigos, 0, sizeof(inimigos));

    InimigoAdiciona(0, INI_ESQUELETO, TileCentro(26, 7));

    InimigoAdiciona(1, INI_ESQUELETO, TileCentro(10, 4));
    InimigoAdiciona(1, INI_ESQUELETO, TileCentro(16, 7));
    InimigoAdiciona(1, INI_ESQUELETO, TileCentro(22, 10));

    InimigoAdiciona(2, INI_MORCEGO, TileCentro(9, 4));
    InimigoAdiciona(2, INI_MORCEGO, TileCentro(15, 8));
    InimigoAdiciona(2, INI_MORCEGO, TileCentro(22, 5));

    InimigoAdiciona(3, INI_MORCEGO,   TileCentro(10, 3));
    InimigoAdiciona(3, INI_MORCEGO,   TileCentro(20, 10));
    InimigoAdiciona(3, INI_ESQUELETO, TileCentro(14, 5));
    InimigoAdiciona(3, INI_ESQUELETO, TileCentro(24, 8));

    Vector2 posPuzzle[3] = {
        TileCentro(8, 3),
        TileCentro(22, 4),
        TileCentro(15, 10)
    };
    for (int i = 0; i < 3; i++) {
        TipoInimigo tipoSortido = (GetRandomValue(0, 1) == 0) ? INI_ESQUELETO : INI_MORCEGO;
        InimigoAdiciona(4, tipoSortido, posPuzzle[i]);
    }

    DragaoInit();
}

static void NovoJogo(void) {
    SalasInit(salas);
    CarregaEntidades();
    ProjeteisLimpa();
    salaAtual = 0;
    entradaTx = 3;
    entradaTy = 7;
    PlayerInit(&jogador, TileCentro(entradaTx, entradaTy));
    estado = JOGANDO;
    fase2Avisada = false;
    Mensagem("Pegue a espada a sua frente e derrote o guarda! (WASD/setas)", 5.0f);
}

static void EntraSala(int dest, int tx, int ty) {
    salaAtual = dest;
    entradaTx = tx;
    entradaTy = ty;
    jogador.pos = TileCentro(tx, ty);
    ProjeteisLimpa();

    if (dest == SALA_BOSS) Mensagem("Derrote o dragao!", 3.0f);
    else if (dest == 4)    Mensagem("Aperte T para reiniciar as caixas", 4.5f);
    else                   Mensagem(salas[dest].nome, 2.5f);
}

static void TentaDeNovo(void) {
    jogador.vida = jogador.vidaMax;
    jogador.invul = 1.5f;
    jogador.atqTempo = 0;
    jogador.pos = TileCentro(entradaTx, entradaTy);
    if (salaAtual == SALA_BOSS) {
        DragaoInit();
        fase2Avisada = false;
    }
    ProjeteisLimpa();
    estado = JOGANDO;
}

static void AtualizaPortas(void) {
    Sala *s = &salas[salaAtual];
    for (int i = 0; i < s->numPortas; i++) {
        Porta *p = &s->portas[i];
        if (p->aberta) continue;
        bool abre = false;
        if (p->cond == COND_INIMIGOS) abre = (InimigosVivos(salaAtual) == 0);
        if (p->cond == COND_PUZZLE)   abre = s->puzzleResolvido;
        if (abre) {
            p->aberta = true;
        }
    }
}

static void ColetaItem(void) {
    Item *it = &salas[salaAtual].item;
    if (!it->ativo) return;
    Rectangle area = { it->pos.x - 14, it->pos.y - 14, 28, 28 };
    if (!CheckCollisionRecs(PlayerRect(&jogador), area)) return;

    it->ativo = false;
    if (it->tipo == ITEM_ESPADA) {
        jogador.temEspada = true;
        Mensagem("Pegou a ESPADA! Aperte ESPACO ou J para atacar.", 4.0f);
    }
    if (it->tipo == ITEM_ESCUDO) {
        jogador.temEscudo = true;
        Mensagem("Pegou o ESCUDO! Bloqueia bolas de fogo pela frente.", 4.0f);
    }
}

static void TestaPassagem(void) {
    Sala *s = &salas[salaAtual];
    int tx = (int)(jogador.pos.x / TILE);
    int ty = (int)(jogador.pos.y / TILE);
    for (int i = 0; i < s->numPortas; i++) {
        Porta *p = &s->portas[i];
        if (p->aberta && p->tx == tx && p->ty == ty) {
            EntraSala(p->destSala, p->spawnTx, p->spawnTy);
            return;
        }
    }
}

void GameStartup(void) {
    camera.target   = (Vector2){ 0, 0 };
    camera.offset   = (Vector2){ 0, HUD_ALTURA };
    camera.rotation = 0.0f;
    camera.zoom     = 1.0f;
    UI_Carregar();
    NovoJogo();
}

void GameUpdate(void) {
    float dt = GetFrameTime();
    if (mensagemTempo > 0) mensagemTempo -= dt;

    if (estado == GAMEOVER) { if (IsKeyPressed(KEY_R)) TentaDeNovo(); return; }
    if (estado == VITORIA)  { if (IsKeyPressed(KEY_R)) NovoJogo();    return; }

    Sala *s = &salas[salaAtual];

    PlayerUpdate(&jogador, s, dt);
    CaixasUpdate(s, dt);
    PuzzleUpdate(s);
    if (IsKeyPressed(KEY_T) && s->numCaixas > 0 && !s->puzzleResolvido) {
        CaixasReset(s, salaAtual);
        Mensagem("Caixas reiniciadas!", 2.0f);
    }

    InimigosUpdate(salaAtual, s, &jogador, dt);

    if (salaAtual == SALA_BOSS) {
        DragaoUpdate(&dragao, &jogador, dt);
        ProjeteisUpdate(&jogador, s, dt);
        if (!fase2Avisada && DragaoFase2(&dragao) && dragao.vida > 0) {
            fase2Avisada = true;
            Mensagem("O dragao ficou furioso! Cuidado com garras e cauda!", 3.5f);
        }
        if (dragao.vida <= 0) estado = VITORIA;
    }

    AtualizaPortas();
    ColetaItem();
    TestaPassagem();

    if (jogador.vida <= 0) estado = GAMEOVER;
}

void GameRender(void) {
    BeginMode2D(camera);
        SalaDesenha(&salas[salaAtual]);
        InimigosDraw(salaAtual);
        if (salaAtual == SALA_BOSS) {
            DragaoDraw(&dragao);
            ProjeteisDraw();
        }
        PlayerDraw(&jogador);
    EndMode2D();

    UI_Desenhar(&jogador, salas[salaAtual].nome, (salaAtual == SALA_BOSS), &dragao);

    if (mensagemTempo > 0 && estado == JOGANDO) {
        int w = MeasureText(mensagem, 20);
        DrawRectangle((screenWidth - w) / 2 - 10, screenHeight - 40, w + 20, 30, Fade(BLACK, 0.7f));
        DrawText(mensagem, (screenWidth - w) / 2, screenHeight - 35, 20, WHITE);
    }

    if (estado == GAMEOVER) {
        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.65f));
        DrawText("VOCE MORREU", screenWidth / 2 - 140, screenHeight / 2 - 40, 40, RED);
        DrawText("Aperte R para tentar de novo", screenWidth / 2 - 150, screenHeight / 2 + 20, 22, WHITE);
    } else if (estado == VITORIA) {
        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.65f));
        DrawText("VOCE VENCEU O DRAGAO!", screenWidth / 2 - 230, screenHeight / 2 - 40, 40, GOLD);
        DrawText("Aperte R para jogar de novo", screenWidth / 2 - 150, screenHeight / 2 + 20, 22, WHITE);
    }
}

void GameShutdown(void) {
    UI_Descarregar();
}

int main(void) {
    InitWindow(screenWidth, screenHeight, "Little Dungeon");
    SetTargetFPS(60);

    GameStartup();
    while (!WindowShouldClose()) {
        GameUpdate();

        BeginDrawing();
        ClearBackground(BLACK);
        GameRender();
        EndDrawing();
    }

    GameShutdown();
    CloseWindow();
    return 0;
}