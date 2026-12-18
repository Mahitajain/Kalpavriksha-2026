#ifndef PROCESS_H
#define PROCESS_H

/* Creating a PCB and simple questions about a single process. */

#include <stdbool.h>
#include "fcfs_scheduler.h"

PCB *create_pcb(const char *name, int pid, int cpu_burst, int io_start_time, int io_duration);
bool process_has_io(const PCB *process);

#endif
