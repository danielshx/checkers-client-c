// sysprak-client.c
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

// Include configuration header
#include "config.h"
#include "common.h"  // FÃ¼r SharedData Struktur
#include "shm.h"     // FÃ¼r SHM-Funktionen
#include <sys/shm.h> // Fuer shmdt
#include "performConnection.h"
#include "spielverlauf.h"
#include "think.h"
#include "protocol.h"
#define DEFAULT_CONFIG_FILE "client.conf"

// Globale Variablen fÃ¼r SHM
static struct SharedData *shared_data = NULL;
static int pipe_write_fd = -1;
static int shm_id = -1;

// Hilfsfunktion: Usage, also wenn Eingabe nicht richtig, zeigt es, welche Informationen fehlen und wie Argumente angegeben werden sollen
static void print_usage(const char *progname) {
    fprintf(stderr, "Usage: %s -g <13-stellige GAME-ID> -p <1|2> [-c <config-file>]\n", progname);
}

// Signal-Handler fÃ¼r SIGUSR1 im Thinker
void sigchld_handler(int sig) {
    (void)sig;
}

void sigusr1_handler(int sig) {
    (void)sig;
    if (shared_data != NULL) {
        printf("Thinker: Signal erhalten, starte Berechnung...\n");
        think(shared_data, pipe_write_fd);
    }
}


int game_id_Check(char* gameID, char* argv[]){
    // prÃ¼fen, dass Game-ID Eingabe stimmt und funktionieren kann! (richtige Angabe, LÃ¤nge, alphanumerisch)
    if (gameID == NULL) {
        fprintf(stderr, "Fehler: Game-ID mit -g fehlt.\n");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (strlen(gameID) != 13) {
        fprintf(stderr, "Fehler: Game-ID muss 13-stellig sein.\n");
        return EXIT_FAILURE;
    }
    // ÃœberprÃ¼fung, ob Game-ID aus alphanumerischen Zeichen besteht
    for (size_t j = 0; j < 13; ++j) {
        if (!isalnum((unsigned char)gameID[j])) {
            fprintf(stderr, "Fehler: Game-ID darf nur aus Buchstaben und Ziffern bestehen.\n");
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}

int player_number_Check(int playernumber, char* argv[]){
    //prÃ¼fen, dass Player-Number entweder 1 oder 2
    if (playernumber != 1 && playernumber != 2) {
        fprintf(stderr, "Fehler: Spielernummer (-p) muss 1 oder 2 sein.\n");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

int varCheck(char* gameID, int playernumber, char* argv[]){   
    if(game_id_Check(gameID, argv)){
        return EXIT_FAILURE;
    }
    if(player_number_Check(playernumber, argv)){
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

void getResponse(ssize_t bytes, char* response){
    if (bytes > 0) {
        response[bytes] = '\0';
        printf("Server: %s\\n", response);
    } else if (bytes == 0) {
        printf("Verbindung vom Server beendet.\n");
    } else {
        perror("recv");
    }
}

int main(int argc, char *argv[]) {

    //printf("DEBUG: Programm startet!\\n");

    // base var assign & check
    
    char *game_id = NULL;
    int player_number = -1;
    char *config_file = DEFAULT_CONFIG_FILE;  // Standard-Konfigurationsdatei

    //for-Schleife geht alle Argumente (ab erstem, also argv[1]) durch
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-g") == 0 && i + 1 < argc) {
            game_id = argv[++i];
        } else if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            player_number = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-c") == 0 && i + 1 < argc) {
            config_file = argv[++i];
        } else {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    if(varCheck(game_id, player_number, argv)){
        return EXIT_FAILURE;
    }

    // Konfiguration laden
    Config config;
    if (load_config(config_file, &config) != 0) {
        fprintf(stderr, "Fehler: Kann Konfigurationsdatei '%s' nicht laden.\n", config_file);
        return EXIT_FAILURE;
    }

    // Shared Memory einrichten
    shared_data = setupSharedMemory(sizeof(struct SharedData), &shm_id);
    if (shared_data == NULL) {
        fprintf(stderr, "FEHLER: Shared Memory konnte nicht eingerichtet werden!\n");
        return EXIT_FAILURE;
    }

    // Shared Memory initialisieren
    memset(shared_data, 0, sizeof(struct SharedData));
    shared_data->ownPlayerNumber = player_number;
    shared_data->numberOfPlayers = 2;  // Dame ist 2-Spieler-Spiel
    strncpy(shared_data->gameName, "Dame", sizeof(shared_data->gameName) - 1);
    shared_data->thinkFlag = 0;  // Initial auf 0 setzen
    
    // fork und Pipe
    pid_t pid;
    int fd[2];  // Pipe: fd[0] = read, fd[1] = write


    if(pipe(fd) < 0) {
        perror("Fehler beim Einrichten der Pipe.\n");
        return EXIT_FAILURE;
    }
    
    if((pid = fork()) < 0) {
        perror("Fehler bei fork().\n");
        return EXIT_FAILURE;
    }

    if(pid == 0){     // child process - Connector

        // socket creation + connect
        struct addrinfo hints;
        struct addrinfo *res = NULL;

        memset(&hints, 0, sizeof(hints));
        hints.ai_family   = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;

        char port_str[16];
        snprintf(port_str, sizeof(port_str), "%d", config.port_number);

        int status = getaddrinfo(config.hostname, port_str, &hints, &res);
        if (status != 0) {
            fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
            close(fd[0]);
            close(fd[1]);
            return EXIT_FAILURE;
        }

        // Socket erstellen und verbinden
    
        int network_socket = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
        if (network_socket == -1) {
            perror("socket");
            freeaddrinfo(res);
            close(fd[0]);
            close(fd[1]);
            return EXIT_FAILURE;
        }
   
        if (connect(network_socket, res->ai_addr, res->ai_addrlen) == -1) {
            perror("connect");
            close(network_socket);
            freeaddrinfo(res);
            close(fd[0]);
            close(fd[1]);
            return EXIT_FAILURE;
        } 
        freeaddrinfo(res);

        // communication

        //printf("Verbindung erfolgreich hergestellt. Starte Protokollphase...\n");
        int connection_status = performConnection(network_socket, fd[0], game_id, player_number, shared_data);
        if (connection_status != 1) {
            fprintf(stderr, "FEHLER: Protokoll-Prolog-Phase ist fehlgeschlagen.\n");
            close(network_socket);
            close(fd[0]);
            close(fd[1]);
        }

        // PIDs in Shared Memory speichern
        shared_data->connectorPID = getpid();
        shared_data->thinkerPID = getppid();
        // Schreibseite der Pipe schlieÃŸen (Connector liest nur)
        close(fd[1]);

        printf("\n=== PROLOG FERTIG - STARTE GAME LOOP ===\n");
    
        fd_set readfds;
        char buffer[256];
        status = 0;
        //Gameloop
        while (1) {
            FD_ZERO(&readfds);
            FD_SET(network_socket, &readfds); // Server
            FD_SET(fd[0], &readfds);         // Thinker (Pipe)

            int max_fd = (network_socket > fd[0]) ? network_socket : fd[0];

            if (select(max_fd + 1, &readfds, NULL, NULL, NULL) < 0) {
                perror("Select Fehler");
                break;
            }

            // Nachricht vom SERVER (z.B. MOVE, WAIT, GAMEOVER)
            if (FD_ISSET(network_socket, &readfds)) {
                status = read_server_response(network_socket, buffer, sizeof(buffer));
                printf("%s\n", buffer);
                if (status <= 0) {
                    printf("Connector: Verbindung zum Server getrennt.\n");
                    break;
                }
                
                int result = spielVerlauf(network_socket, buffer, shared_data);
                
                if (result == 0) break;
                if (result == 2) {
                    kill(getppid(), SIGUSR1); //MOVE wurde erkannt!
                }
            }

            // Nachricht vom THINKER (Pipe) -> Zug verschicken
            if (FD_ISSET(fd[0], &readfds)) {
                char moveBuffer[64];
                memset(moveBuffer, 0, sizeof(moveBuffer));
                ssize_t n = read(fd[0], moveBuffer, sizeof(moveBuffer)-1);
                
                if (n > 0) {
                    moveBuffer[strcspn(moveBuffer, "\n")] = 0; 
                    printf("Connector: Zug erhalten: '%s'\n", moveBuffer);
                    
                    // Leeren Zug nicht senden (Schutz vor Race Condition)
                    if (strlen(moveBuffer) == 0) continue;

                    char outMsg[128];
                    snprintf(outMsg, sizeof(outMsg), "PLAY %s\n", moveBuffer);
                    send(network_socket, outMsg, strlen(outMsg), 0);

                    char confirmBuffer[256];
                    memset(confirmBuffer, 0, sizeof(confirmBuffer));
                    // Wir warten hier kurz blockierend auf das "+ MOVEOK"
                    int moveStatus = read_server_response(network_socket, confirmBuffer, sizeof(confirmBuffer));
                    if (moveStatus > 0) {
                        printf("%s\n", confirmBuffer);
                    }
                }
            }
        }

        // end connection
        printf("Connector beendet sich.\n");
        shutdown(network_socket, SHUT_RDWR);
        close(network_socket);
        close(fd[0]);  // Pipe schlieÃŸen
        shmdt(shared_data);  // SHM nur detachen, Parent loescht
        exit(EXIT_SUCCESS);
    }

    else if(pid > 0) {     // parent process - Thinker
        
        // PIDs in Shared Memory speichern  
        shared_data->thinkerPID = getpid();
        shared_data->connectorPID = pid;
        
        // Leseseite der Pipe schlieÃŸen (Thinker schreibt nur)
        close(fd[0]);
        pipe_write_fd = fd[1];  // Globale Variable fÃ¼r Signal-Handler

        // Signal-Handler fÃ¼r SIGUSR1 einrichten
        signal(SIGUSR1, sigusr1_handler);
        signal(SIGCHLD, sigchld_handler);
        
        printf("=== THINKER PROZESS GESTARTET ===\n");
        //printf("Thinker PID: %d\n", getpid());
        //printf("Connector PID: %d\n", pid);
        //printf("Warte auf SIGUSR1 Signal...\n");

        // Gameloop
        int status;
        pid_t result = waitpid(0, &status, WNOHANG);


        while(result == 0) {
            pause();
            //signal erhalten
            // think();
            // pipe schicken
            //abbrechen
            //pause();
            //if (kill(pid, 0) == -1) {
            //    printf("Connector nicht mehr erreichbar, Thinker beendet sich.\n");
            //    break;
            //}
            result = waitpid(0, &status, WNOHANG);
        }
        
        printf("=== THINKER BEENDET SICH ===\n");
        close(fd[1]);  // Pipe schlieÃŸen
        wait(NULL);
        
        // Shared Memory aufraeumen (nur Parent)
        if (shm_id != -1 && shared_data != NULL) {
            removeSHM(shm_id, shared_data);
        }
        
        return EXIT_SUCCESS;
    }

    return EXIT_SUCCESS;
}