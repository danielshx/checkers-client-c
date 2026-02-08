#include <stdio.h>
#include <string.h>
 #include <stdlib.h>

#include "spielverlauf.h"
#include "protocol.h"

int spielVerlauf(int FileDeskriptor, char *server_response, struct SharedData *shared_data) {
    printf("Spielverlauf gestartet...\n");

    char buffer[256];
    int status;

    //3 Befehlssequenzen
    if (strstr(server_response, "WAIT") != NULL) {
        snprintf(buffer, sizeof(buffer), "OKWAIT\n");
        send(FileDeskriptor, buffer, strlen(buffer), 0);
        printf("Client: %s", buffer);
        fflush(stdout);
        return 1;
    }

    else if (strstr(server_response, "MOVE") != NULL) {
        printf("Move erkannt, lese Board...\n");
        fflush(stdout);
        //Zugzeit holen
        //char zugzeit_str[16];
        //getVariable(2, server_response, zugzeit_str, sizeof(zugzeit_str));
        //int zugzeit_ms = atoi(zugzeit_str);
        //printf("Man hat %d ms Zeit fÃ¼r den Zug.\n", zugzeit_ms);

        //spielphase spielzug muss in zugzeit abgeschlossen sein?!

        //+ BOARD lesen und printen
        //status = read_server_response(FileDeskriptor, server_response, sizeof(server_response));
        //if (status != 1) return -1;
        //printf("Server: %s\n", server_response);
        status = read_server_response(FileDeskriptor, server_response, 256);
        if (status <= 0) return -1;
        
        int rowCount = 0;
        while(rowCount < 8) {
            status = read_server_response(FileDeskriptor, server_response, sizeof(buffer));
            if (status < 1) return -1;

            if (strstr(server_response, "ENDBOARD") != NULL) {
                break;
            }

            if (server_response[0] == '+') {
                for (int col = 0; col < 8; col++) {
                    char stein[4];
                    getVariable(col + 2, server_response, stein, sizeof(stein));
                    shared_data->gameBoard[rowCount][col] = stein[0];
                    //printf("DEBUG SHM: Habe '%c' in Zeile %d, Spalte %d geschrieben.\n", shared_data->gameBoard[rowCount][col], rowCount, col);
                }
                rowCount++;
                printf("Zeile %d eingelesen: %s\n", rowCount, server_response);
            }
        }

        if (strstr(server_response, "ENDBOARD") == NULL) {
             status = read_server_response(FileDeskriptor, server_response, 256);
             printf("Server: %s\n", server_response);
        }

        //send(FileDeskriptor, "THINKING\n", 9, 0);
        //printf("Client: THINKING gesendet.\n");
        //THINKING senden
        snprintf(buffer, sizeof(buffer), "THINKING\n");
        send(FileDeskriptor, buffer, strlen(buffer), 0);
        printf("Client: %s", buffer);

        //+ OKTHINK empfangen
        status = read_server_response(FileDeskriptor, server_response, 256);
        if (status != 1 || strstr(server_response, "OKTHINK") == NULL) {
            fprintf(stderr, "Fehler: OKTHINK nicht empfangen\n");
            return -1;
        }
        printf("Server: %s\n", server_response);
        return 2; // singal, dass board fertig, wecke thinker
    }


    else if (strstr(server_response, "GAMEOVER") != NULL) {
        //+ BOARD Header lesen
        status = read_server_response(FileDeskriptor, server_response, 256);
        printf("Server: %s\n", server_response);

        // Board-Zeilen konsumieren bis ENDBOARD
        while (1) {
            status = read_server_response(FileDeskriptor, server_response, 256);
            if (status < 0) break;
            printf("Server: %s\n", server_response);
            if (strstr(server_response, "ENDBOARD") != NULL) break;
        }

        printf("Spiel beendet (GAMEOVER).\n");
        return 0;
    }



    return 1;
}