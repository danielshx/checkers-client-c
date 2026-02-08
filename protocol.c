#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <unistd.h>

#include "protocol.h"

int responsePrefix(char * Response){
    if (Response == NULL) return -1;

    char *ptr = Response;
    while (*ptr != '\0' && isspace((unsigned char)*ptr)) {
        ptr++;
    }

    if (*ptr == '+') {
        return 1;  // Positiv
    } else if (*ptr == '-') {
        return 0;  // Negativ (Server schickt Fehlermeldung)
    }

    return -1;
}


void getVariable(int spaces, char *Response, char *target, size_t target_size){
    int count=0;
    int i=0;
    int j=0;

    // Zielpuffer zuerst leeren
    memset(target, 0, target_size);

    while(count < spaces + 1 && Response[i] != '\0') {
        if (Response[i] == ' ') {
           count++;
        } else if (count == spaces) {
            // Nur kopieren, wenn noch Platz im Zielpuffer (Sicherheit!)
            if (j < (int)target_size - 1) {
                target[j] = Response[i];
                j++;
            }   
        }
        i++;
    }
    target[j] = '\0'; //String sicher abschließen!  
}

// Gibt den Status (1:+, 0:-, -1:Fehler) zurück
int read_server_response(int fd, char *buffer, size_t buffer_size) {
    size_t total_read = 0;
    char c;
    ssize_t n;

    // Lese Zeichen für Zeichen, bis ein Zeilenumbruch oder Pufferende kommt
    while (total_read < buffer_size - 1) {
        n = recv(fd, &c, 1, 0); // Einzelnes Byte lesen
        if (n > 0) {
            if (c == '\n') break; // Zeile zu Ende
            buffer[total_read++] = c;
        } else if (n == 0) {
            fprintf(stderr, "Verbindung vom Server geschlossen.\n");
            return -1;
        } else {
            perror("recv error");
            return -1;
        }
    }
    buffer[total_read] = '\0';

    // Debugging: was wirklich ankommt
    // printf("DEBUG-READ: [%s]\n", buffer);

    return responsePrefix(buffer);
}
