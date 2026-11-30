#ifndef PLAYER_H_
#define PLAYER_H_

#include <raylib.h>
#include <math.h>
#include "mapa.h"

#define PLAYER_TAM 22

typedef struct {
    Vector2 pos;
    Vector2 dir;
    float   vel;
    int     vida, vidaMax;
    float   invul;
    float   atqTempo;
    bool    temEspada;
    bool    temEscudo;
} Player;

static inline Rectangle PlayerRect(const Player *p) {
    return (Rectangle){ p->pos.x - PLAYER_TAM / 2.0f, p->pos.y - PLAYER_TAM / 2.0f,
                        PLAYER_TAM, PLAYER_TAM };
}

static inline Rectangle PlayerEspada(const Player *p) {
    float s = 32.0f;
    Vector2 c = { p->pos.x + p->dir.x * 28.0f, p->pos.y + p->dir.y * 28.0f };
    return (Rectangle){ c.x - s / 2, c.y - s / 2, s, s };
}

static inline void PlayerInit(Player *p, Vector2 pos) {
    p->pos = pos;
    p->dir = (Vector2){ 1, 0 };
    p->vel = 165.0f;
    p->vidaMax = 4;
    p->vida = p->vidaMax;
    p->invul = 0;
    p->atqTempo = 0;
    p->temEspada = false;
    p->temEscudo = false;
}

static inline void PlayerDano(Player *p, int dano) {
    if (p->invul > 0 || p->vida <= 0) return;
    p->vida -= dano;
    p->invul = 1.0f;
}

static inline void PlayerUpdate(Player *p, Sala *s, float dt) {
    Vector2 mov = { 0, 0 };
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) mov.x += 1;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  mov.x -= 1;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  mov.y += 1;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    mov.y -= 1;

    if (p->atqTempo <= 0) {
        if (mov.x != 0 && mov.y == 0) p->dir = (Vector2){ mov.x, 0 };
        if (mov.y != 0 && mov.x == 0) p->dir = (Vector2){ 0, mov.y };
    }

    float len = sqrtf(mov.x * mov.x + mov.y * mov.y);
    if (len > 0) { mov.x /= len; mov.y /= len; }

    float passoX = mov.x * p->vel * dt;
    if (passoX != 0) {
        p->pos.x += passoX;
        Rectangle r = PlayerRect(p);
        if (ParedeColide(s, r)) {
            p->pos.x -= passoX;
        } else {
            Caixa *c = CaixaEm(s, r);
            if (c) {
                p->pos.x -= passoX;
                CaixaEmpurra(s, c, passoX > 0 ? 1 : -1, 0);
            }
        }
    }

    float passoY = mov.y * p->vel * dt;
    if (passoY != 0) {
        p->pos.y += passoY;
        Rectangle r = PlayerRect(p);
        if (ParedeColide(s, r)) {
            p->pos.y -= passoY;
        } else {
            Caixa *c = CaixaEm(s, r);
            if (c) {
                p->pos.y -= passoY;
                CaixaEmpurra(s, c, 0, passoY > 0 ? 1 : -1);
            }
        }
    }

    if (p->invul > 0)    p->invul -= dt;
    if (p->atqTempo > 0) p->atqTempo -= dt;

    if (p->temEspada && p->atqTempo <= 0 &&
        (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_J)))
        p->atqTempo = 0.20f;
}

static inline void PlayerDraw(const Player *p) {
    if (p->invul > 0 && ((int)(p->invul * 10) % 2 == 0)) return;

    // [SPRITES] Substituir o corpo do jogador (usar p->dir para orientacao)
    DrawRectangleRec(PlayerRect(p), SKYBLUE);
    DrawCircle((int)(p->pos.x + p->dir.x * 6), (int)(p->pos.y + p->dir.y * 6), 3, DARKBLUE);

    // [SPRITES] Substituir pelo sprite do escudo equipado na frente do jogador
    if (p->temEscudo) {
        int ew = (p->dir.x != 0) ? 5 : 18;
        int eh = (p->dir.y != 0) ? 5 : 18;
        int ex = (int)(p->pos.x + p->dir.x * 13) - ew / 2;
        int ey = (int)(p->pos.y + p->dir.y * 13) - eh / 2;
        DrawRectangle(ex, ey, ew, eh, BLUE);
        DrawRectangleLines(ex, ey, ew, eh, WHITE);
    }

    // [SPRITES] Substituir pela animacao/sprite do golpe de espada
    if (p->atqTempo > 0) {
        Rectangle e = PlayerEspada(p);
        DrawRectangleRec(e, Fade(WHITE, 0.35f));
        DrawLineEx(p->pos, (Vector2){ p->pos.x + p->dir.x * 36, p->pos.y + p->dir.y * 36 },
                   4, LIGHTGRAY);
    }
}

#endif