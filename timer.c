// timer.c
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>

static volatile sig_atomic_t ticks = 0;
static volatile sig_atomic_t got_int = 0;

void handle_alrm(int sig) {
    (void)sig;
    ticks++;        // count each second
    alarm(1);       // re-arm for the next second (alarm is one-shot)
}

void handle_int(int sig) {
    (void)sig;
    got_int = 1;    // tell main to exit
}

int main(void) {
    time_t start = time(NULL);

    // install handlers BEFORE starting the alarm
    signal(SIGALRM, handle_alrm);
    signal(SIGINT, handle_int);

    alarm(1);   // first tick after 1 second

    while (!got_int) {
        pause();    // sleep until a signal arrives
    }

    time_t end = time(NULL);
    long elapsed = (long)(end - start);

    printf("\nTotal execution time: %ld seconds\n", elapsed);
    printf("SIGALRM ticks counted: %d\n", ticks);
    return 0;
}
