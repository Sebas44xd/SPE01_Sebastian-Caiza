fieecec@localhost:~$ nano SPE01_Caiza_Sebastian.c
fieecec@localhost:~$ gcc -Wall SPE01_Caiza_Sebastian.c -o temporizador
./temporizador 3
Faltan 3 segundos...
Faltan 2 segundos...
Faltan 1 segundos...
BOOM
fieecec@localhost:~$ cat SPE01_Caiza_Sebastian.c
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t tiempo;

void mi_manejador(int s) {
    if (tiempo > 0) {
// Imprimir cuánto falta
 // Restar 1 al tiempo
 // Volver a armar la alarma con alarm(1)

        printf("Faltan %d segundos...\n", tiempo);
        tiempo--;
        alarm(1);
    } else {
        printf("BOOM\n");
        exit(0);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <segundos>\n", argv[0]);
        return 1;
    }

    tiempo = atoi(argv[1]);
    if (tiempo <= 0) {
        printf("Por favor ingrese un numero entero mayor a 0.\n");
        return 1;
    }

    signal(SIGALRM, mi_manejador);
    alarm(1);

    while (1) {
        pause();
    }

    return 0;
}
fieecec@localhost:~$ 
