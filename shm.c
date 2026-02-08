#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>   // FÃ¼r Inter-Process Communication (IPC)
#include <sys/shm.h>   // FÃ¼r Shared Memory Befehle
#include <errno.h>
#include "shm.h"

struct SharedData* setupSharedMemory(int size, int *out_shmID) {
    // 1. Shared Memory Segment anlegen
    // IPC_PRIVATE: Sorgt dafÃ¼r, dass nur verwandte Prozesse (Vater/Kind) rankommen.
    // 0644 | IPC_CREAT: Lese-/Schreibrechte setzen und Segment erstellen, falls es noch nicht da ist.
    int shmID = shmget(IPC_PRIVATE, size, 0644 | IPC_CREAT);
    
    // Fehlerbehandlung: Falls das Betriebssystem keinen Speicher rausrÃ¼ckt
    if (shmID == -1) {
        perror("Fehler bei shmget (Speicher konnte nicht reserviert werden)");
        exit(EXIT_FAILURE);
    }

    // shmID nach aussen geben, damit der Aufrufer aufraeumen kann
    if (out_shmID) *out_shmID = shmID;

    // 2. Den Speicher an unseren Adressraum anhÃ¤ngen (attachen)
    // Wir lassen das OS entscheiden, wo genau im RAM der Speicher liegt (NULL).
    void* ptr = shmat(shmID, NULL, 0);

    // Checken, ob das AnhÃ¤ngen geklappt hat
    if (ptr == (void *) -1) {
        perror("Fehler bei shmat (Speicher konnte nicht angehÃ¤ngt werden)");
        exit(EXIT_FAILURE);
    }
    
    // Den Pointer zurÃ¼ckgeben, damit wir die Struktur nutzen kÃ¶nnen
    return (struct SharedData*) ptr;
}

void removeSHM(int shmID, struct SharedData *ptr) {
    if (shmdt(ptr) == -1) {
        perror("Fehler beim Trennen des Shared Memory (shmdt)");
    }

    if (shmctl(shmID, IPC_RMID, NULL) == -1) {
        perror("Fehler beim LÃ¶schen des Shared Memory (shmctl IPC_RMID)");
    } else {
        printf("Shared Memory erfolgreich gelÃ¶scht (ID: %d).\n", shmID);
    }
}