#include <stdio.h>
#include <signal.h>
#include <unistd.h>


static volatile sig_atomic_t got_alarm = 0;

void handle_alrm(int sig) {
    (void)sig;
    printf("Hello World!\n");
    fflush(stdout);
    got_alarm = 1;
}

int main(void) {
    signal(SIGALRM, handle_alrm);
    alarm(5);

    while (!got_alarm) {
        pause(); // wait for signal
    }

    printf("Turing was right!\n");
    return 0;
}

