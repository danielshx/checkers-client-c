#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include"performConnection.h"
#include "common.h"
#include "config.h"
#include "protocol.h"


int performConnection(int FileDeskriptor, int pipe_fd, const char *game_id, int player_number, struct SharedData *shared_data) {
    (void)pipe_fd;

    char server_response[256];
    char buffer[256]; //Puffer fÃ¼r die zu sendenden Daten
    //char* message;
    int status;
    
    // Server accepting connections check

    status = read_server_response(FileDeskriptor, server_response, sizeof(server_response));
    if (status != 1) return -1;
    printf("Server: %s\n", server_response);


    // Client version check

    snprintf(buffer, sizeof(buffer), "VERSION 3.1\n");
    send(FileDeskriptor, buffer, strlen(buffer), 0);
    printf("Client: %s", buffer);
    
    read_server_response(FileDeskriptor, server_response, sizeof(server_response));
    //printf("Server (Info): %s\n", server_response);

    status = read_server_response(FileDeskriptor, server_response, sizeof(server_response));
    if (status != 1) return -1;
    printf("Server: %s\n", server_response);

    // --> ID senden, also mit game_id Argument
    snprintf(buffer, sizeof(buffer), "ID %s\n", game_id);
    send(FileDeskriptor, buffer, strlen(buffer), 0);
    printf("Client: %s", buffer);
    fflush(stdout);


    // Gamekind-Name

    status = read_server_response(FileDeskriptor, server_response, sizeof(server_response));
    if (status != 1) return -1;
    printf("Server: %s\n", server_response);

    getVariable(2, server_response, shared_data->gamekindname, sizeof(shared_data->gamekindname));

    // Game Name

    status = read_server_response(FileDeskriptor, server_response, sizeof(server_response));
    if (status != 1) return -1;
    printf("Server: %s\n", server_response);
    
    getVariable(1, server_response, shared_data->gameName, sizeof(shared_data->gameName));

    // Playernumber + Playername

    //PLAYER senden
    snprintf(buffer, sizeof(buffer), "PLAYER %d\n", player_number - 1);
    send(FileDeskriptor, buffer, strlen(buffer), 0);
    printf("Client: PLAYER %d\n", player_number);
    fflush(stdout);

    // jede Serverzeile ablesen bis Prolog-Phase laut Protokoll zu Ende
    while (1) {
        status = read_server_response(FileDeskriptor, server_response, sizeof(server_response));
        if (status != 1) return -1;

        printf("Server: %s\n", server_response);
        fflush(stdout);

        // Wir prÃ¼fen, ob Server "ENDPLAYERS" geschickt hat -> Signal, dass Prolog fertig
        if (strstr(server_response, "ENDPLAYERS") != NULL) break;

        if (strstr(server_response, "YOU") != NULL) {
            char n[16];
            getVariable(2, server_response, n, 16);
            shared_data->ownPlayerNumber = atoi(n);
            getVariable(3, server_response, shared_data->playerList[shared_data->ownPlayerNumber].name, sizeof(shared_data->playerList[0].name));
            shared_data->playerList[shared_data->ownPlayerNumber].number = shared_data->ownPlayerNumber;
            //shared_data->playerList[shared_data->ownPlayerNumber].isReady = 1;
        }

        else if (isdigit(server_response[2])) {
            char n[16];
            getVariable(1, server_response, n, 16);
            int idx = atoi(n);

            if (idx >= 0 && idx < 8) {
                shared_data->playerList[idx].number = idx;
                getVariable(2, server_response, shared_data->playerList[idx].name, 64);

                getVariable(3, server_response, n, sizeof(n));
                shared_data->playerList[idx].isReady = atoi(n);
            }
        }

    }

    return 1;

}