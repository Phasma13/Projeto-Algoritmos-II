#ifndef UI_H_
#define UI_H_

#include <raylib.h>
#include "player.h"
#include "dragao.h"

void UI_Carregar(void);
void UI_Desenhar(const Player *jogador, const char *nomeSala, bool ehBoss, const Dragao *boss);
void UI_Descarregar(void);

#endif