#include <stdio.h>
#include <stdbool.h>
#include "report.h"
#include "queue.h"
#include "process.h"

void print_results(Scheduler *scheduler, int process_count){
    PCB *finished[MAX_PROCESSES];
    int finished_count = 0;
    bool any_killed = false;

    /* empty the terminated queue */
    while (!queue_is_empty(&scheduler->terminated_queue)) {
        PCB *process = queue_pop(&scheduler->terminated_queue);

        if (process->was_killed) {
            any_killed = true;
        }
        finished[finished_count++] = process;
    }

    for (int sorted_end = 1; sorted_end < finished_count; sorted_end++) {
        PCB *key_process = finished[sorted_end];
        int position = sorted_end - 1;

        while (position >= 0 && finished[position]->pid > key_process->pid) {
            finished[position + 1] = finished[position];
            position--;
        }
        finished[position + 1] = key_process;
    }

    printf("\n--- Results (%d processes) ---\n", process_count);
    if (any_killed) {
        printf("%-6s %-16s %-5s %-4s %-12s %-11s %-7s\n",
               "PID", "Name", "CPU", "IO", "Status", "Turnaround", "Waiting");
    }
    else {
        printf("%-6s %-16s %-5s %-4s %-11s %-7s\n",
               "PID", "Name", "CPU", "IO", "Turnaround", "Waiting");
    }

    for (int result_index = 0; result_index < finished_count; result_index++) {
        const PCB *process = finished[result_index];
        int io_time = process_has_io(process) ? process->io_duration : 0;

        if (any_killed) {
            char status_text[MAX_NAME_LENGTH];

            if (process->was_killed) {
                snprintf(status_text, sizeof(status_text), "KILLED at %d", process->completion_time);
                printf("%-6d %-16s %-5d %-4d %-12s %-11s %-7s\n",
                       process->pid, process->name, process->cpu_burst, io_time,
                       status_text, "-", "-");
            }
            else {
                int turnaround_time = process->completion_time;
                int waiting_time = turnaround_time - process->cpu_burst;

                printf("%-6d %-16s %-5d %-4d %-12s %-11d %-7d\n",
                       process->pid, process->name, process->cpu_burst, io_time,
                       "OK", turnaround_time, waiting_time);
            }
        }
        else {
            int turnaround_time = process->completion_time;
            int waiting_time = turnaround_time - process->cpu_burst;

            printf("%-6d %-16s %-5d %-4d %-11d %-7d\n",
                   process->pid, process->name, process->cpu_burst, io_time,
                   turnaround_time, waiting_time);
        }
    }
}
