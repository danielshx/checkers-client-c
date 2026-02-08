// config.c
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Standardwerte für Konfiguration
#define DEFAULT_HOSTNAME "sysprak.priv.lab.nm.ifi.lmu.de"
#define DEFAULT_PORT 1357
#define DEFAULT_GAME_KIND "Checkers"

// Hilfsfunktion zum Entfernen von Leerzeichen am Anfang und Ende
static char* trim(char* str) {
    // Leerzeichen am Anfang entfernen
    while (isspace(*str)) str++;
    
    if (*str == '\0') return str; // Nur Leerzeichen
    
    // Leerzeichen am Ende entfernen
    char* end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) end--;
    
    *(end + 1) = '\0';
    return str;
}

// Standardkonfiguration setzen
void set_default_config(Config *config) {
    strcpy(config->hostname, DEFAULT_HOSTNAME);
    config->port_number = DEFAULT_PORT;
    strcpy(config->game_kind_name, DEFAULT_GAME_KIND);
}

// Konfigurationsdatei laden und parsen
int load_config(const char *config_filename, Config *config) {
    FILE *file = fopen(config_filename, "r");
    if (!file) {
        fprintf(stderr, "Warnung: Kann Konfigurationsdatei '%s' nicht öffnen. Verwende Standardkonfiguration.\n", 
                config_filename);
        set_default_config(config);
        return 0; // Trotzdem erfolgreich mit Standardwerten
    }

    // Standardwerte setzen
    set_default_config(config);

    char line[512];
    int line_number = 0;

    while (fgets(line, sizeof(line), file)) {
        line_number++;
        
        // Kommentare und leere Zeilen überspringen
        char *trimmed_line = trim(line);
        if (*trimmed_line == '\0' || *trimmed_line == '#') {
            continue;
        }

        // Nach '=' suchen
        char *equals_pos = strchr(trimmed_line, '=');
        if (!equals_pos) {
            fprintf(stderr, "Warnung: Ungültige Zeile %d in %s (kein '=' gefunden): %s\n", 
                    line_number, config_filename, trimmed_line);
            continue;
        }

        // Parameter und Wert trennen
        *equals_pos = '\0';
        char *param_name = trim(trimmed_line);
        char *param_value = trim(equals_pos + 1);

        // Parameter verarbeiten
        if (strcmp(param_name, "Hostname") == 0) {
            strncpy(config->hostname, param_value, sizeof(config->hostname) - 1);
            config->hostname[sizeof(config->hostname) - 1] = '\0';
        } 
        else if (strcmp(param_name, "PortNumber") == 0) {
            int port = atoi(param_value);
            if (port > 0 && port <= 65535) {
                config->port_number = port;
            } else {
                fprintf(stderr, "Warnung: Ungültiger Port '%s' in Zeile %d. Verwende Standardport %d.\n", 
                        param_value, line_number, DEFAULT_PORT);
            }
        } 
        else if (strcmp(param_name, "GameKindName") == 0) {
            strncpy(config->game_kind_name, param_value, sizeof(config->game_kind_name) - 1);
            config->game_kind_name[sizeof(config->game_kind_name) - 1] = '\0';
        } 
        else {
            fprintf(stderr, "Warnung: Unbekannter Parameter '%s' in Zeile %d.\n", 
                    param_name, line_number);
        }
    }

    fclose(file);
    
    //printf("Konfiguration geladen aus: %s\n", config_filename);
    //printf("  Hostname: %s\n", config->hostname);
    //printf("  Port: %d\n", config->port_number);
    //printf("  GameKind: %s\n", config->game_kind_name);
    
    return 0;
}