#ifndef DRAGAO_H_
#define DRAGAO_H_

#include <raylib.h>
#include <math.h>
#include "mapa.h"
#include "player.h"

#define MAX_PROJ   32
#define DRAGAO_W   96
#define DRAGAO_H   80
#define DRAGAO_Y   84

typedef struct { Vector2 pos, vel; bool ativo; } Projetil;

typedef enum { DR_PARADO, DR_TELEGRAFA, DR_ATACA } DragaoEstado;
typedef enum { ATQ_FOGO, ATQ_GARRA, ATQ_CAUDA }    DragaoAtaque;

typedef struct {
    Vector2      pos;
    int          vida, vidaMax;
    float        invul;
    DragaoEstado estado;
    DragaoAtaque ataque;
    float        timer;
    float        dirX;
} Dragao;

static Projetil projeteis[MAX_PROJ];
static Dragao   dragao;

static inline void ProjeteisLimpa(void) {
    for (int i = 0; i < MAX_PROJ; i++) projeteis[i].ativo = false;
}

static inline void ProjetilAdd(Vector2 pos, Vector2 vel) {
    for (int i = 0; i < MAX_PROJ; i++)
        if (!projeteis[i].ativo) { projeteis[i] = (Projetil){ pos, vel, true }; return; }
}

static inline void ProjeteisUpdate(Player *p, const Sala *s, float dt) {
    for (int i = 0; i < MAX_PROJ; i++) {
        Projetil *b = &projeteis[i];
        if (!b->ativo) continue;
        b->pos.x += b->vel.x * dt;
        b->pos.y += b->vel.y * dt;

        if (b->pos.x < 0 || b->pos.y < 0 ||
            TileSolido(s, (int)(b->pos.x / TILE), (int)(b->pos.y / TILE))) {
            b->ativo = false;
            continue;
        }
        if (CheckCollisionCircleRec(b->pos, 8, PlayerRect(p))) {
            bool bloqueou = false;
            if (p->temEscudo) {
                float dx = b->pos.x - p->pos.x;
                float dy = b->pos.y - p->pos.y;
                float dist = sqrtf(dx * dx + dy * dy);
                if (dist > 0.001f) {
                    float dot = (dx / dist) * p->dir.x + (dy / dist) * p->dir.y;
                    if (dot > 0.35f) bloqueou = true;
                }
            }
            if (!bloqueou) PlayerDano(p, 1);
            b->ativo = false;
        }
    }
}

static inline void ProjeteisDraw(void) {
    // [SPRITES] Substituir os circulos pelo sprite da bola de fogo
    for (int i = 0; i < MAX_PROJ; i++) {
        if (!projeteis[i].ativo) continue;
        DrawCircleV(projeteis[i].pos, 8, ORANGE);
        DrawCircleV(projeteis[i].pos, 4, YELLOW);
    }
}

static inline void DragaoInit(void) {
    dragao.pos     = (Vector2){ SALA_COLS * TILE / 2.0f, DRAGAO_Y };
    dragao.vidaMax = 8;
    dragao.vida    = 8;
    dragao.invul   = 0;
    dragao.estado  = DR_PARADO;
    dragao.ataque  = ATQ_FOGO;
    dragao.timer   = 1.5f;
    dragao.dirX    = 1;
}

static inline bool DragaoFase2(const Dragao *d) { return d->vida <= d->vidaMax / 2; }

static inline Rectangle DragaoRect(const Dragao *d) {
    return (Rectangle){ d->pos.x - DRAGAO_W / 2.0f, d->pos.y - DRAGAO_H / 2.0f, DRAGAO_W, DRAGAO_H };
}

static inline Rectangle DragaoZonaGarra(const Dragao *d) {
    return (Rectangle){ d->pos.x - 70, d->pos.y + 40, 140, 90 };
}

static inline Rectangle DragaoZonaCauda(const Dragao *d, int lado) {
    if (lado == 0) return (Rectangle){ d->pos.x - 240, d->pos.y - 30, 192, 80 };
    return (Rectangle){ d->pos.x + 48, d->pos.y - 30, 192, 80 };
}

static inline Rectangle Infla(Rectangle r, float m) {
    return (Rectangle){ r.x - m, r.y - m, r.width + 2 * m, r.height + 2 * m };
}

static inline void DragaoAtira(const Dragao *d, const Player *p) {
    Vector2 boca = { d->pos.x, d->pos.y + 40 };
    float base = atan2f(p->pos.y - boca.y, p->pos.x - boca.x);
    float vel  = DragaoFase2(d) ? 260.0f : 210.0f;
    float desvios[3] = { -0.35f, 0.0f, 0.35f };
    for (int k = 0; k < 3; k++) {
        float a = base + desvios[k];
        ProjetilAdd(boca, (Vector2){ cosf(a) * vel, sinf(a) * vel });
    }
}

static inline void DragaoEscolheAtaque(Dragao *d, const Player *p) {
    d->ataque = ATQ_FOGO;

    if (DragaoFase2(d) && GetRandomValue(0, 99) < 65) {
        if (CheckCollisionPointRec(p->pos, Infla(DragaoZonaGarra(d), 24)))
            d->ataque = ATQ_GARRA;
        else if (CheckCollisionPointRec(p->pos, Infla(DragaoZonaCauda(d, 0), 24)) ||
                 CheckCollisionPointRec(p->pos, Infla(DragaoZonaCauda(d, 1), 24)))
            d->ataque = ATQ_CAUDA;
    }

    d->estado = DR_TELEGRAFA;
    d->timer  = (d->ataque == ATQ_FOGO) ? 0.45f : (d->ataque == ATQ_GARRA ? 0.7f : 0.8f);
}

static inline void DragaoUpdate(Dragao *d, Player *p, float dt) {
    if (d->vida <= 0) return;
    if (d->invul > 0) d->invul -= dt;

    float minX = 160.0f;
    float maxX = (SALA_COLS * TILE) - 160.0f;

    switch (d->estado) {
    case DR_PARADO:
        d->pos.x += d->dirX * (DragaoFase2(d) ? 100.0f : 70.0f) * dt;
        if (d->pos.x > maxX) { d->pos.x = maxX; d->dirX = -1; }
        if (d->pos.x < minX) { d->pos.x = minX; d->dirX =  1; }
        d->timer -= dt;
        if (d->timer <= 0) DragaoEscolheAtaque(d, p);
        break;

    case DR_TELEGRAFA:
        d->timer -= dt;
        if (d->timer <= 0) {
            d->estado = DR_ATACA;
            if (d->ataque == ATQ_FOGO) { DragaoAtira(d, p); d->timer = 0.1f; }
            else                       { d->timer = (d->ataque == ATQ_GARRA) ? 0.25f : 0.30f; }
        }
        break;

    case DR_ATACA:
        if (d->ataque == ATQ_GARRA) {
            if (CheckCollisionRecs(PlayerRect(p), DragaoZonaGarra(d))) PlayerDano(p, 1);
        } else if (d->ataque == ATQ_CAUDA) {
            if (CheckCollisionRecs(PlayerRect(p), DragaoZonaCauda(d, 0)) ||
                CheckCollisionRecs(PlayerRect(p), DragaoZonaCauda(d, 1))) PlayerDano(p, 1);
        }
        d->timer -= dt;
        if (d->timer <= 0) {
            d->estado = DR_PARADO;
            d->timer  = DragaoFase2(d) ? 0.9f : 1.2f;
        }
        break;
    }

    if (CheckCollisionRecs(PlayerRect(p), Infla(DragaoRect(d), 4))) PlayerDano(p, 1);

    if (p->atqTempo > 0 && d->invul <= 0 &&
        CheckCollisionRecs(PlayerEspada(p), DragaoRect(d))) {
        d->vida--;
        d->invul = 0.7f;
    }
}

static inline void DragaoDraw(const Dragao *d) {
    if (d->vida <= 0) return;
    bool f2 = DragaoFase2(d);

    // [SPRITES] Efeitos/sprites de aviso e golpe de garra e cauda
    if (d->estado != DR_PARADO && d->ataque != ATQ_FOGO) {
        float a = (d->estado == DR_ATACA) ? 0.75f : 0.25f;
        if (d->ataque == ATQ_GARRA) {
            DrawRectangleRec(DragaoZonaGarra(d), Fade(RED, a));
        } else {
            DrawRectangleRec(DragaoZonaCauda(d, 0), Fade(RED, a));
            DrawRectangleRec(DragaoZonaCauda(d, 1), Fade(RED, a));
        }
    }
    if (d->estado == DR_TELEGRAFA && d->ataque == ATQ_FOGO)
        DrawCircle((int)d->pos.x, (int)d->pos.y + 40, 6 + (0.45f - d->timer) * 30, ORANGE);

    // [SPRITES] Substituir os retangulos do corpo, asas e cabeca pelo sprite do dragao (f2 = fase furiosa)
    Color corpo = (f2 ? (Color){ 160, 45, 45, 255 } : (Color){ 50, 130, 60, 255 });
    Color asa   = (f2 ? (Color){ 110, 30, 30, 255 } : (Color){ 30, 90, 40, 255 });
    if (d->invul > 0 && ((int)(d->invul * 20) % 2 == 0)) corpo = WHITE;

    DrawRectangle((int)d->pos.x - DRAGAO_W / 2 - 34, (int)d->pos.y - 24, 34, 56, asa);
    DrawRectangle((int)d->pos.x + DRAGAO_W / 2,      (int)d->pos.y - 24, 34, 56, asa);
    DrawRectangleRec(DragaoRect(d), corpo);
    DrawRectangle((int)d->pos.x - 24, (int)d->pos.y + 22, 48, 28, corpo);
    DrawCircle((int)d->pos.x - 12, (int)d->pos.y + 32, 4, YELLOW);
    DrawCircle((int)d->pos.x + 12, (int)d->pos.y + 32, 4, YELLOW);
}

#endif