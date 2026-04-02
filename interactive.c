/*
 * interactive.c
 *
 * Sleeps for CLICK_INTERVAL_MS between "clicks" and reports:
 *   - elapsed time since click (ms, 3 decimals)
 *   - instantaneous jitter for THIS click (ms, 3 decimals)
 *
 * jitter_ms = actual_interval_ms - CLICK_INTERVAL_MS
 *
 * Usage:
 *   ./interactive <runtime_seconds>
 */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define CLICK_INTERVAL_MS 100.0


int main(int argc, char *argv[]) {
    if (argc != 2){
        printf("Usage: ./interactive <run-seconds>\n");
    }
    else{
        double total_run = 0;
        int run_seconds = atoi(argv[1]);

        while (total_run < run_seconds){
            struct timespec start;
            struct timespec end;

            clock_gettime(CLOCK_MONOTONIC, &start);
            usleep(CLICK_INTERVAL_MS * 1000);
            clock_gettime(CLOCK_MONOTONIC, &end);
            
            double elapsed_ms = (end.tv_sec * 1000.0 + end.tv_nsec / 1e6) - (start.tv_sec * 1000.0 + start.tv_nsec / 1e6);
            double jitter = (elapsed_ms - CLICK_INTERVAL_MS);

            printf("[click] elapsed=%.3f ms  jitter=%.3f ms\n", elapsed_ms, jitter);

            //convert elapsed_ms into seconds
            elapsed_ms = (elapsed_ms / 1000);
            
            total_run += elapsed_ms;
        }
    }
}
