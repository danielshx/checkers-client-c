// config.h
#ifndef CONFIG_H
#define CONFIG_H

#include <netinet/in.h>

// Konfigurationsstruktur
typedef struct {
    char hostname[256];           // Hostname des Gameservers
    int port_number;             // Portnummer (im korrekten Format für htons())
    char game_kind_name[64];     // Art des Spieles (hier: Checkers)
} Config;

// Funktionsprototypen
int load_config(const char *config_filename, Config *config);
void set_default_config(Config *config);

#endif // CONFIG_H