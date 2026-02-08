#ifndef OUTPUT_H
#define OUTPUT_H

// Diese Funktion prüft, ob die Antwort vom Server ein Fehler ist (-).
// Rückgabe: 1 bei Fehler, 0 wenn alles okay ist.
int output_checkError(char *buffer);

// Diese Funktion kümmert sich um die schöne Ausgabe der Prolog-Phase.
// Sie analysiert den Text und gibt menschenlesbare Infos aus.
void output_handleProlog(char *buffer);

#endif