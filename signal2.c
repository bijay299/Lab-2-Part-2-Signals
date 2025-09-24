#define _POSIX_C_SOURCE 200809L
// signal2.c — race-free, repeats forever
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

static volatile sig_atomic_t cycle_ready = 0;

static void handle_alrm(int sig) {
    (void)sig;
    const char *msg = "Hello World!\n";
    write(STDOUT_FILENO, msg, 13);  // async-signal-safe
    cycle_ready = 1;
    alarm(5);                       // re-arm
}

int main(void) {
    // Install SIGALRM handler
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handle_alrm;
    sa.sa_flags = SA_RESTART;               // restart pause-ish syscalls
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    // Block SIGALRM while we check the flag to avoid races
    sigset_t block_alrm, prev_mask, suspend_mask;
    sigemptyset(&block_alrm);
    sigaddset(&block_alrm, SIGALRM);
    if (sigprocmask(SIG_BLOCK, &block_alrm, &prev_mask) == -1) {
        perror("sigprocmask");
        return 1;
    }

    // Start timer
    alarm(5);

    // suspend_mask = prev_mask with SIGALRM unblocked
    suspend_mask = prev_mask;
    sigdelset(&suspend_mask, SIGALRM);

    for (;;) {
        while (!cycle_ready) {
            sigsuspend(&suspend_mask);  // atomically unblock-wait-reblock
        }
        cycle_ready = 0;

        // Safe to use stdio outside handlers
        printf("Turing was right!\n");
        fflush(stdout);
        // loop; handler already re-armed the alarm
    }
}
