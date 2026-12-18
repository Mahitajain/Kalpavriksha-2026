#ifndef INPUT_PARSER_H
#define INPUT_PARSER_H

/* Reads process lines and KILL lines from stdin and validates them. */

#include "fcfs_scheduler.h"

void read_input(PCBTable *table, Scheduler *scheduler, PCB *input_order[],
                int *process_count, KillEvent kill_events[], int *kill_count);

#endif
