#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "process.h"

PCB *create_pcb(const char *name, int pid, int cpu_burst, int io_start_time, int io_duration){
    PCB *process = calloc(1, sizeof(PCB));

    if (process == NULL) {
        fprintf(stderr, "Out of memory while creating a PCB\n");
        exit(EXIT_FAILURE);
    }
    strncpy(process->name, name, MAX_NAME_LENGTH - 1);
    process->pid = pid;
    process->cpu_burst = cpu_burst;
    process->io_start_time = io_start_time;
    process->io_duration = io_duration;
    process->state = STATE_READY;
    return process;
}

bool process_has_io(const PCB *process){
    return process->io_start_time > 0 && process->io_duration > 0;
}
