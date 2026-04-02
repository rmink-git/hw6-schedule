/*
 * sched_test.c
 *
 * Run:
 *   ./sched_test <num-hogs> <runtime-seconds>
 *
 * Required behavior:
 *   1) fork+exec CPU hogs first
 *   2) fork+exec interactive last (passing runtime-seconds)
 *   3) waitpid() for interactive process
 *   4) kill hogs
 *   5) reap remaining children
 */

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <pthread.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <num_hogs> <runtime_seconds>\n", argv[0]);
        return 1;
    }

    //store our number of hogs
    int num_hogs = atoi(argv[1]);

    //create an array to hold our hog threads
    pid_t hogs[num_hogs];

    //fork and exec hogs
    for (int i = 0; i < atoi(argv[1]); i++){
        hogs[i] = fork();

        if (hogs[i] < 0){
            perror("Failed to fork cpu_hog\n");
            exit(1);
        }
        else if (hogs[i] == 0){
            char *hog_args[] = {"./cpu_hog", NULL};
            execv("./cpu_hog", hog_args);
        }
        else{
            continue;
        }
    }

    //fork and exec interactive process
    pid_t interact_fork = fork();

    if (interact_fork < 0){
        perror("Failed to fork interactive\n");
        exit(1);
    }
    else if (interact_fork == 0){
        char *inter_args[] = {"./interactive", argv[2], NULL};
        execv("./interactive", inter_args);
    }
    else{
        waitpid(interact_fork, NULL, 0);
    }
    
    //kill and reap hog processes
    for (int i = 0; i <= num_hogs; i++){
        kill(hogs[i], SIGKILL);
        wait(NULL);
    }

    return 0;
}