#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "output.h"

// Farben für die Konsole (macht es übersichtlicher)
#define COLOR_RED     "\x1b[31m"
#define COLOR_GREEN   "\x1b[32m"
#define COLOR_BLUE    "\x1b[34m"
#define COLOR_RESET   "\x1b[0m"

// Name angepasst an output.h
int output_checkError(char *buffer) {
    // Falls der Buffer leer ist
    if (buffer == NULL) return 1;

    // Protokoll: Ein '-' am Anfang bedeutet Fehler
    if (buffer[0] == '-') {
        // Wir geben die Fehlermeldung rot aus
        // buffer + 2 überspringt das "- " am Anfang
        fprintf(stderr, COLOR_RED "Server Error: %s" COLOR_RESET "\n", buffer + 2);
        return 1; // Fehler signalisieren
    }
    return 0; // Kein Fehler
}

// Name angepasst an output.h
void output_handleProlog(char *buffer) {
    // Sicherheitscheck: Ist die Nachricht positiv?
    if (buffer[0] != '+') return;

    // Wir schauen uns den Text NACH dem "+ " an (also ab Index 2)
    char *msg = buffer + 2;

    // Fall 1: Server Version (Der Anfang)
    // "MNM Gameserver <Version> accepting connections"
    if (strncmp(msg, "MNM Gameserver", 14) == 0) {
        printf(COLOR_GREEN ">>> Verbunden mit dem Gameserver!" COLOR_RESET "\n");
        printf("Info: %s", msg); // Originalnachricht ist informativ genug
    }
    
    // Fall 2: Spielart und Name
    // "PLAYING <GameKind-Name>"
    else if (strncmp(msg, "PLAYING", 7) == 0) {
        char gameKind[50];
        // Wir extrahieren das Wort nach PLAYING
        sscanf(msg, "PLAYING %s", gameKind);
        printf("Spielart: " COLOR_BLUE "%s" COLOR_RESET "\n", gameKind);
    }

    // Fall 3: Die eigene Spieler-Info (WICHTIG!)
    // "YOU <Nummer> <Name>"
    else if (strncmp(msg, "YOU", 3) == 0) {
        int myNum;
        char myName[50];
        // Wir holen uns die Nummer und den Namen aus dem String
        sscanf(msg, "YOU %d %s", &myNum, myName);
        
        printf("\n----------------------------------\n");
        printf("BEITRITT ERFOLGREICH!\n");
        printf("Du bist Spieler Nr.: " COLOR_BLUE "%d" COLOR_RESET "\n", myNum);
        printf("Dein Name: %s\n", myName);
        printf("----------------------------------\n\n");
    }

    // Fall 4: Anzahl der Spieler insgesamt
    // "TOTAL <Anzahl>"
    else if (strncmp(msg, "TOTAL", 5) == 0) {
        int total;
        sscanf(msg, "TOTAL %d", &total);
        printf("Anzahl der Spieler in dieser Partie: %d\n", total);
    }

    // Fall 5: Liste der Mitspieler
    // Format: "<Nummer> <Name> <Bereit>" (z.B. "0 SpielerA 1")
    else if (msg[0] >= '0' && msg[0] <= '9') {
        int pNum, pReady;
        char pName[50];
        // Parsen: Zahl, String, Zahl
        int items = sscanf(msg, "%d %s %d", &pNum, pName, &pReady);
        
        if (items == 3) {
            printf(" -> Mitspieler gefunden: %s (Nr. %d) [Bereit: %s]\n", 
                   pName, pNum, (pReady ? "JA" : "NEIN"));
        }
    }
    
    // Fall 6: Ende der Spielerliste
    else if (strncmp(msg, "ENDPLAYERS", 10) == 0) {
        printf("Alle Spielerdaten empfangen. Warte auf Spielstart...\n");
    }
}