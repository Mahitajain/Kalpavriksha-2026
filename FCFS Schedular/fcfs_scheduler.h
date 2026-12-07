#ifndef FCFS_SCHEDULER_H
#define FCFS_SCHEDULER_H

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

int hash_pid(int pid);
PCB *table_find(const PCBTable *table, int pid);
void table_insert(PCBTable *table, PCB *process);
void table_free_all(PCBTable *table);

void queue_init(Queue *queue);
bool queue_is_empty(const Queue *queue);
void queue_push(Queue *queue, PCB *process);
PCB *queue_pop(Queue *queue);
bool queue_remove(Queue *queue, int pid);

bool parse_number(const char *text, int *result);
bool is_kill_keyword(const char *text);
PCB *create_pcb(const char *name, int pid, int cpu_burst, int io_start_time, int io_duration);
void read_input(PCBTable *table, Scheduler *scheduler, PCB *input_order[],
                int *process_count, KillEvent kill_events[], int *kill_count);

void scheduler_init(Scheduler *scheduler);
bool process_has_io(const PCB *process);
void terminate_process(Scheduler *scheduler, PCB *process, bool killed);
void apply_kill(Scheduler *scheduler, PCBTable *table, int pid);
void advance_io(Scheduler *scheduler);
void update_running_process(Scheduler *scheduler);
void run_simulation(Scheduler *scheduler, PCBTable *table, int process_count,
                    const KillEvent kill_events[], int kill_count);
void print_results(Scheduler *scheduler, int process_count);

#endif
