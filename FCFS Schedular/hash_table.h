#ifndef HASH_TABLE_H
#define HASH_TABLE_H

/* PID -> PCB lookup table (separate chaining). It owns every PCB. */

#include "fcfs_scheduler.h"

PCB *table_find(const PCBTable *table, int pid);
void table_insert(PCBTable *table, PCB *process);
void table_free_all(PCBTable *table);

#endif
