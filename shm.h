#ifndef SHM_H
#define SHM_H

#include "common.h" // Wir brauchen das struct von oben

// Funktion, um den Shared Memory zu erstellen.
// Gibt einen Pointer auf unseren gemeinsamen Speicherbereich zurÃ¼ck.
struct SharedData* setupSharedMemory(int size, int *out_shmID);

void removeSHM(int shmID, struct SharedData *ptr);

#endif