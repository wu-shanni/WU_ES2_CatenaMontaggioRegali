#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <time.h>

#define NUM_GIOCATTOLI 10

int main() {
    int pipeAB[2]; // pipe elfo A -> elfo b
    int pipeBC[2]; // pipe elfo b -> elfo c

    pid_t pidA, pidB, pidC;

    pipe(pipeAB);
    pipe(pipeBC);

    // elfo A:
    pidA = fork();

    if (pidA == 0) {
        close(pipeAB[0]); // chiude lettura
        close(pipeBC[0]);
        close(pipeBC[1]);

        srand(time(NULL));

        // crea 10 giocattoli con peso da 1 a 20 kg
        for (int i = 0; i < NUM_GIOCATTOLI; i++) {
            int peso = rand() % 20 + 1;
            printf("Elfo A: invio giocattolo da %d kg\n", peso);
            write(pipeAB[1], &peso, sizeof(peso));
            sleep(1);
        }

        close(pipeAB[1]);
        exit(0);
    }


    // elfo B:
    pidB = fork();

    if (pidB == 0) {
        close(pipeAB[1]); // chiude scrittura AB
        close(pipeBC[0]); // chiude lettura BC

        int peso;

        // se pesa 15 kg o meno lo accetta
        while (read(pipeAB[0], &peso, sizeof(peso)) > 0) {
            if (peso <= 15) {
                printf("Elfo B: giocattolo da %d kg accettato\n", peso);
                write(pipeBC[1], &peso, sizeof(peso));
            } else {
                printf("Elfo B: giocattolo da %d kg scartato\n", peso);
            }
        }

        close(pipeAB[0]);
        close(pipeBC[1]);
        exit(0);
    }

    // elfo C:
    pidC = fork();

    if (pidC == 0) {
        close(pipeAB[0]);
        close(pipeAB[1]);
        close(pipeBC[1]); // chiude scrittura

        int peso;
        int totale = 0;
        int count = 0;

        // calcola peso totale
        while (read(pipeBC[0], &peso, sizeof(peso)) > 0) {
            printf("Elfo C: ricevuto giocattolo da %d kg\n", peso);
            totale += peso;
            count++;
        }

        printf("\nPeso totale della slitta: %d kg con %d giocattoli\n", totale, count);

        close(pipeBC[0]);
        exit(0);
    }

    close(pipeAB[0]);
    close(pipeAB[1]);
    close(pipeBC[0]);
    close(pipeBC[1]);

    return 0;
}