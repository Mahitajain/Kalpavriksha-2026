#ifndef FCFS_SCHEDULER_H
#define FCFS_SCHEDULER_H

/* Constants and data types shared by every module of the scheduler. */

#include <stdbool.h>

#define HASH_TABLE_SIZE         31
#define MAX_NAME_LENGTH         32
#define MAX_LINE_LENGTH         128
#define MAX_PROCESSES           100
#define MAX_KILL_EVENTS         100
#define FIELDS_IN_PROCESS_LINE  5
#define FIELDS_IN_KILL_LINE     3
#define TOKEN_DELIMITERS        " \t\r\n"

#ifndef TICK_DELAY_SECONDS
#define TICK_DELAY_SECONDS      1
#endif

typedef enum {
    STATE_READY,
    STATE_RUNNING,
    STATE_WAITING,
    STATE_TERMINATED
} ProcessState;

typedef struct PCB {
    char name[MAX_NAME_LENGTH];
    int pid;
    int cpu_burst;
    int io_start_time;
    int io_duration;
    int cpu_time_done;
    int io_time_left;
    int completion_time;
    bool was_killed;
    ProcessState state;
    struct PCB *next_in_bucket;
} PCB;

typedef struct {
    PCB *buckets[HASH_TABLE_SIZE];
} PCBTable;

typedef struct QueueNode {
    PCB *process;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head;
    QueueNode *tail;
    int size;
} Queue;

typedef struct {
    int pid;
    int kill_time;
} KillEvent;

typedef struct {
    Queue ready_queue;
    Queue waiting_queue;
    Queue terminated_queue;
    PCB *running_process;
    int clock;
    int terminated_count;
} Scheduler;

#endif
