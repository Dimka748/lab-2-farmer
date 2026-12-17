#ifndef SAVE_H
#define SAVE_H

#include "player.h"

int save_player(Player *p);
int load_player(Player **p, int *day, int *hour);

#endif