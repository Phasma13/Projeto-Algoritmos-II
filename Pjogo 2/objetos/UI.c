#include "UI.h"

void UI_Carregar(void) {
    // [SPRITES] Carregar aqui as texturas da HUD (ex: coracoes, icones de espada/escudo)
}

void UI_Desenhar(const Player *jogador, const char *nomeSala, bool ehBoss, const Dragao *boss) {
    int larguraTela = GetScreenWidth();

    DrawRectangle(0, 0, larguraTela, HUD_ALTURA, (Color){ 20, 20, 28, 255 });
    DrawRectangle(0, HUD_ALTURA - 4, larguraTela, 4, DARKGRAY);

    DrawText(nomeSala, 24, 18, 24, RAYWHITE);
    DrawText(jogador->temEspada ? "[ESPADA EQUIPADA]" : "Sem espada", 24, 58, 18,
             jogador->temEspada ? LIGHTGRAY : GRAY);
    DrawText(jogador->temEscudo ? "[ESCUDO EQUIPADO]" : "Sem escudo", 230, 58, 18,
             jogador->temEscudo ? SKYBLUE : GRAY);

    if (ehBoss && boss->vida > 0) {
        DrawText("DRAGAO", 470, 22, 20, ORANGE);
        for (int i = 0; i < boss->vidaMax; i++) {
            Color c = (i < boss->vida) ? ORANGE : (Color){ 70, 45, 20, 255 };
            DrawRectangle(470 + i * 26, 52, 22, 18, c);
            DrawRectangleLines(470 + i * 26, 52, 22, 18, BLACK);
        }
    }

    int inicioX = larguraTela - 230;
    DrawText("- VIDA -", inicioX + 25, 16, 22, RED);

    // [SPRITES] Substituir os quadrados vermelhos pelos sprites de coracao cheio e vazio
    int tamanhoCoracao = 32;
    int espacamento = 42;
    for (int i = 0; i < jogador->vidaMax; i++) {
        int posX = inicioX + (i * espacamento);
        int posY = 48;

        if (i < jogador->vida) {
            DrawRectangle(posX, posY, tamanhoCoracao, tamanhoCoracao, RED);
            DrawRectangleLines(posX, posY, tamanhoCoracao, tamanhoCoracao, WHITE);
        } else {
            DrawRectangleLinesEx((Rectangle){ posX, posY, tamanhoCoracao, tamanhoCoracao }, 3, MAROON);
        }
    }
}

void UI_Descarregar(void) {
    // [SPRITES] Descarregar aqui as texturas da HUD com UnloadTexture
}