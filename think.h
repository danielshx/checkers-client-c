#ifndef THINK_H
#define THINK_H

#include "shm.h"
#include "common.h"

int queenmove(char color, int row, int col, int direction, struct SharedData *shared_data);
long convertQueenZug(int res, int row, int col);

int findmove(char color, int row, int col, struct SharedData *shared_data);
int convertZug(int way, int row, int col);

long schleifeZugFinden(char color, struct SharedData *shared_data, int round);

void think(struct SharedData *shared_data, int pipe_fd);

#endif