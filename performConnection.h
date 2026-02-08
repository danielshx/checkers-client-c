#ifndef PERFORMCONNECTION_H
#define PERFORMCONNECTION_H

#include "common.h"

int performConnection(int FileDeskriptor, int pipe_fd, const char *game_id, int player_number, struct SharedData *shared_data);

#endif