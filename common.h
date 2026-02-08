#ifndef COMMON_H
#define COMMON_H

#include <sys/types.h> // Für pid_t

struct Player {
    int number;
    char name[64];  // Geändert von int zu char array für Namen
    int isReady;
};

// In diesem Struct speichern wir alle Variablen, die wir im Shared Memory teilen wollen.
// Sowohl der Thinker als auch der Connector greifen hierauf zu.
struct SharedData {
    char gameName[256];       // Name des Spiels
    int ownPlayerNumber;     // Unsere Spielernummer
    int numberOfPlayers;     // Gesamtanzahl der Spieler 
    char gamekindname[256];
    
    pid_t thinkerPID;        // Prozess-ID vom Thinker
    pid_t connectorPID;      // Prozess-ID vom Connector
    
    // SHM-Sicherheitsflag für Meilenstein 3
    int thinkFlag;           // Flag: 1 = Thinker soll denken, 0 = idle
    
    // Platz für weitere Spieldaten (z.B. Spielfeld) kommt später hier rein
    struct Player playerList[8]; // 8 da meiste spiele nicht über 8 spieler brauchen
    
    // Platz für Spielfeld (wird später benötigt)
    char gameBoard[8][8];    // 8x8 Spielfeld für Dame
};

#endif