#ifndef INIMIGOS_H_
#define INIMIGOS_H_

#include <raylib.h>
#include <math.h>
#include <string.h>
#include "mapa.h"
#include "player.h"

#define MAX_INIMIGOS 8

typedef enum { INI_ESQUELETO, INI_MORCEGO } TipoInimigo;

typedef struct {
    TipoInimigo tipo;
    Vector2 pos;
    int     vida;
    float   invul;
    float   t;
    bool    ativo;
} Inimigo;

static Inimigo inimigos[NUM_SALAS][MAX_INIMIGOS];

static inline float InimigoTam(const Inimigo *e) { return e->tipo == INI_MORCEGO ? 18.0f : 24.0f; }

static inline Rectangle InimigoRect(const Inimigo *e) {
    float t = InimigoTam(e);
    return (Rectangle){ e->pos.x - t / 2, e->pos.y - t / 2, t, t };
}

static inline void InimigoAdiciona(int sala, TipoInimigo tipo, Vector2 pos) {
    for (int i = 0; i < MAX_INIMIGOS; i++) {
        Inimigo *e = &inimigos[sala][i];
        if (!e->ativo) {
            e->tipo  = tipo;
            e->pos   = pos;
            e->vida  = (tipo == INI_MORCEGO) ? 1 : 2;
            e->invul = 0;
            e->t     = GetRandomValue(0, 628) / 100.0f;
            e->ativo = true;
            return;
        }
    }
}

static inline int InimigosVivos(int sala) {
    int n = 0;
    for (int i = 0; i < MAX_INIMIGOS; i++) if (inimigos[sala][i].ativo) n++;
    return n;
}

static inline void InimigoMove(Inimigo *e, Sala *s, float px, float py) {
    bool voa = (e->tipo == INI_MORCEGO);
    e->pos.x += px;
    if (voa ? ParedeColide(s, InimigoRect(e)) : SalaColide(s, InimigoRect(e))) e->pos.x -= px;
    e->pos.y += py;
    if (voa ? ParedeColide(s, InimigoRect(e)) : SalaColide(s, InimigoRect(e))) e->pos.y -= py;
}

static inline void InimigosUpdate(int idx, Sala *s, Player *p, float dt) {
    for (int i = 0; i < MAX_INIMIGOS; i++) {
        Inimigo *e = &inimigos[idx][i];
        if (!e->ativo) continue;

        if (e->invul > 0) e->invul -= dt;
        e->t += dt;

        float dx = p->pos.x - e->pos.x;
        float dy = p->pos.y - e->pos.y;
        float dist = sqrtf(dx * dx + dy * dy);

        if (p->atqTempo > 0 && e->invul <= 0 &&
            CheckCollisionRecs(InimigoRect(e), PlayerEspada(p))) {
            e->vida--;
            e->invul = 0.4f;
            if (dist > 1.0f) InimigoMove(e, s, -dx / dist * 16.0f, -dy / dist * 16.0f);
            if (e->vida <= 0) { e->ativo = false; continue; }
        }

        if (e->invul <= 0.25f && dist > 1.0f) {
            if (e->tipo == INI_ESQUELETO) {
                if (dist < 280.0f)
                    InimigoMove(e, s, dx / dist * 65.0f * dt, dy / dist * 65.0f * dt);
            } else {
                float ang = atan2f(dy, dx) + sinf(e->t * 3.0f) * 1.0f;
                InimigoMove(e, s, cosf(ang) * 110.0f * dt, sinf(ang) * 110.0f * dt);
            }
        }

        if (CheckCollisionRecs(InimigoRect(e), PlayerRect(p)))
            PlayerDano(p, 1);
    }
}

static inline void InimigosDraw(int idx) {
    for (int i = 0; i < MAX_INIMIGOS; i++) {
        const Inimigo *e = &inimigos[idx][i];
        if (!e->ativo) continue;
        bool flash = e->invul > 0;
        Rectangle r = InimigoRect(e);

        if (e->tipo == INI_ESQUELETO) {
            // [SPRITES] Substituir pelo sprite do esqueleto (usar 'flash' para tint vermelho ao levar dano)
            DrawRectangleRec(r, flash ? RED : RAYWHITE);
            DrawRectangle((int)e->pos.x - 6, (int)e->pos.y - 4, 4, 4, BLACK);
            DrawRectangle((int)e->pos.x + 2, (int)e->pos.y - 4, 4, 4, BLACK);
            DrawRectangle((int)e->pos.x - 4, (int)e->pos.y + 4, 8, 2, BLACK);
        } else {
            // [SPRITES] Substituir pelo sprite animado do morcego (usar 'flash' para tint branco ao levar dano)
            float bat = sinf(e->t * 18.0f) * 4.0f;
            Color c = flash ? WHITE : (Color){ 130, 60, 170, 255 };
            DrawRectangle((int)e->pos.x - 16, (int)(e->pos.y - 3 - bat), 10, 6, c);
            DrawRectangle((int)e->pos.x + 6,  (int)(e->pos.y - 3 - bat), 10, 6, c);
            DrawRectangleRec(r, c);
            DrawRectangle((int)e->pos.x - 4, (int)e->pos.y - 3, 2, 2, YELLOW);
            DrawRectangle((int)e->pos.x + 2, (int)e->pos.y - 3, 2, 2, YELLOW);
        }
    }
}

#endif