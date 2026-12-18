#ifndef SCHEDULER_H
#define SCHEDULER_H

/* The FCFS simulation: tick loop, kills, I/O and state changes. */

#include "fcfs_scheduler.h"

void scheduler_init(Scheduler *scheduler);
void run_simulation(Scheduler *scheduler, PCBTable *table, int process_count,
                    const KillEvent kill_events[], int kill_count);

#endif
