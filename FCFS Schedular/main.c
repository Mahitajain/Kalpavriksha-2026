/*
 * FCFS CPU scheduler simulation.
 *
 * Build (MSVC):  cl /nologo main.c hash_table.c queue.c process.c input_parser.c scheduler.c report.c /Fe:fcfs_scheduler.exe
 * Build (gcc):   gcc -Wall -o fcfs_scheduler main.c hash_table.c queue.c process.c input_parser.c scheduler.c report.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fcfs_scheduler.h"
#include "hash_table.h"
#include "input_parser.h"
#include "scheduler.h"
#include "report.h"

int main(void){
    PCBTable table;
    Scheduler scheduler;
    PCB *input_order[MAX_PROCESSES];
    KillEvent kill_events[MAX_KILL_EVENTS];
    int process_count = 0;
    int kill_count = 0;

    memset(&table, 0, sizeof(table));
    scheduler_init(&scheduler);

    read_input(&table, &scheduler, input_order, &process_count, kill_events, &kill_count);

    if (process_count == 0) {
        printf("No processes entered, nothing to simulate.\n");
        return EXIT_SUCCESS;
    }

    run_simulation(&scheduler, &table, process_count, kill_events, kill_count);
    print_results(&scheduler, process_count);

    table_free_all(&table);
    return EXIT_SUCCESS;
}
