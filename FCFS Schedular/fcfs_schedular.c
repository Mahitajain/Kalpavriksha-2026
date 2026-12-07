#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "fcfs_scheduler.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

int hash_pid(int pid)
{
    return pid % HASH_TABLE_SIZE;
}

PCB *table_find(const PCBTable *table, int pid)
{
    PCB *current = table->buckets[hash_pid(pid)];

    while (current != NULL) {
        if (current->pid == pid) {
            return current;
        }
        current = current->next_in_bucket;
    }
    return NULL;
}

void table_insert(PCBTable *table, PCB *process)
{
    int bucket_index = hash_pid(process->pid);

    process->next_in_bucket = table->buckets[bucket_index];
    table->buckets[bucket_index] = process;
}

void table_free_all(PCBTable *table)
{
    for (int bucket_index = 0; bucket_index < HASH_TABLE_SIZE; bucket_index++) {
        PCB *current = table->buckets[bucket_index];

        while (current != NULL) {
            PCB *to_free = current;
            current = current->next_in_bucket;
            free(to_free);
        }
        table->buckets[bucket_index] = NULL;
    }
}

void queue_init(Queue *queue)
{
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;
}

bool queue_is_empty(const Queue *queue)
{
    return queue->size == 0;
}

void queue_push(Queue *queue, PCB *process)
{
    QueueNode *new_node = malloc(sizeof(QueueNode));

    if (new_node == NULL) {
        fprintf(stderr, "Memory Allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    new_node->process = process;
    new_node->next = NULL;

    if (queue->tail == NULL) {
        queue->head = new_node;
    } 
    else {
        queue->tail->next = new_node;
    }
    queue->tail = new_node;
    queue->size++;
}

PCB *queue_pop(Queue *queue)
{
    if (queue->head == NULL) {
        return NULL;
    }

    QueueNode *front_node = queue->head;
    PCB *process = front_node->process;

    queue->head = front_node->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(front_node);
    queue->size--;
    return process;
}

// Removes the process with the given PID from anywhere in the queue. 
bool queue_remove(Queue *queue, int pid)
{
    QueueNode *previous = NULL;
    QueueNode *current = queue->head;

    while (current != NULL) {
        if (current->process->pid == pid) {
            if (previous == NULL) {
                queue->head = current->next;
            } 
            else {
                previous->next = current->next;
            }
            if (current == queue->tail) {
                queue->tail = previous;
            }
            free(current);
            queue->size--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}


// Accepts "-" as 0 so the tables in the assignment can be pasted as is. 
bool parse_number(const char *text, int *result)
{
    if (strcmp(text, "-") == 0) {
        *result = 0;
        return true;
    }

    char *end_of_number;
    long value = strtol(text, &end_of_number, 10);

    if (end_of_number == text || *end_of_number != '\0' || value < 0) {
        return false;
    }
    *result = (int)value;
    return true;
}

bool is_kill_keyword(const char *text)
{
    const char *keyword = "KILL";

    if (strlen(text) != strlen(keyword)) {
        return false;
    }
    for (size_t letter_index = 0; letter_index < strlen(keyword); letter_index++) {
        if (toupper((unsigned char)text[letter_index]) != keyword[letter_index]) {
            return false;
        }
    }
    return true;
}

PCB *create_pcb(const char *name, int pid, int cpu_burst, int io_start_time, int io_duration)
{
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

void read_input(PCBTable *table, Scheduler *scheduler,PCB *input_order[], int *process_count,KillEvent kill_events[], int *kill_count)
{
    char line[MAX_LINE_LENGTH];

    printf("Enter processes as: <name> <pid> <burst> <io_start> <io_duration>\n");
    printf("Enter kill events as: KILL <pid> <time>\n");
    printf("Blank line (or Ctrl+D) to start the simulation.\n\n");

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[FIELDS_IN_PROCESS_LINE + 1];
        int token_count = 0;
        char *token = strtok(line, TOKEN_DELIMITERS);

        while (token != NULL && token_count < FIELDS_IN_PROCESS_LINE + 1) {
            tokens[token_count++] = token;
            token = strtok(NULL, TOKEN_DELIMITERS);
        }

        if (token_count == 0) {
            break;
        }

        if (is_kill_keyword(tokens[0])) {
            int target_pid, kill_time;

            if (token_count != FIELDS_IN_KILL_LINE|| !parse_number(tokens[1], &target_pid)|| !parse_number(tokens[2], &kill_time)) {
                printf("  Skipped bad KILL line (expected: KILL <pid> <time>)\n");
                continue;
            }
            if (*kill_count >= MAX_KILL_EVENTS) {
                printf("  Too many kill events, ignoring this one\n");
                continue;
            }
            kill_events[*kill_count].pid = target_pid;
            kill_events[*kill_count].kill_time = kill_time;
            (*kill_count)++;
            continue;
        }

        int pid, cpu_burst, io_start_time, io_duration;

        if (token_count != FIELDS_IN_PROCESS_LINE||!parse_number(tokens[1], &pid)|| !parse_number(tokens[2], &cpu_burst) || !parse_number(tokens[3], &io_start_time)|| !parse_number(tokens[4], &io_duration)) {
            printf("  Skipped bad process line\n");
            continue;
        }
        if (pid == 0 || cpu_burst == 0) {
            printf("  PID and burst time must be greater than 0\n");
            continue;
        }
        if (table_find(table, pid) != NULL) {
            printf("  PID %d already exists, skipping\n", pid);
            continue;
        }
        if (*process_count >= MAX_PROCESSES) {
            printf("  Process limit reached, skipping\n");
            continue;
        }

        PCB *process = create_pcb(tokens[0], pid, cpu_burst, io_start_time, io_duration);
        table_insert(table, process);
        queue_push(&scheduler->ready_queue, process);
        input_order[(*process_count)++] = process;
    }
}

void scheduler_init(Scheduler *scheduler)
{
    queue_init(&scheduler->ready_queue);
    queue_init(&scheduler->waiting_queue);
    queue_init(&scheduler->terminated_queue);
    scheduler->running_process = NULL;
    scheduler->clock = 0;
    scheduler->terminated_count = 0;
}

bool process_has_io(const PCB *process)
{
    return process->io_start_time > 0 && process->io_duration > 0;
}

void terminate_process(Scheduler *scheduler, PCB *process, bool killed)
{
    process->state = STATE_TERMINATED;
    process->was_killed = killed;
    process->completion_time = scheduler->clock;
    queue_push(&scheduler->terminated_queue, process);
    scheduler->terminated_count++;
}

// A kill is applied at the start of its tick, wherever the process is
void apply_kill(Scheduler *scheduler, PCBTable *table, int pid)
{
    PCB *process = table_find(table, pid);

    if (process == NULL || process->state == STATE_TERMINATED) {
        return;
    }

    if (process->state == STATE_RUNNING) {
        scheduler->running_process = NULL;
    } 
    else if (process->state == STATE_READY) {
        queue_remove(&scheduler->ready_queue, pid);
    } 
    else if (process->state == STATE_WAITING) {
        queue_remove(&scheduler->waiting_queue, pid);
    }

    printf("[t=%2d] KILL    %s (PID %d)\n", scheduler->clock, process->name, process->pid);
    terminate_process(scheduler, process, true);
}

// I/O of every waiting process runs in parallel, so all of them tick down. 
void advance_io(Scheduler *scheduler)
{
    int waiting_count = scheduler->waiting_queue.size;

    for (int index = 0; index < waiting_count; index++) {
        PCB *process = queue_pop(&scheduler->waiting_queue);

        process->io_time_left--;
        if (process->io_time_left == 0) {
            process->state = STATE_READY;
            queue_push(&scheduler->ready_queue, process);
            printf("[t=%2d] I/O DONE %s (PID %d) -> ready\n",
                   scheduler->clock, process->name, process->pid);
        } 
        else {
            queue_push(&scheduler->waiting_queue, process);
        }
    }
}

// Checks what the running process does at the end of the tick it just used.
void update_running_process(Scheduler *scheduler)
{
    PCB *process = scheduler->running_process;

    if (process == NULL) {
        return;
    }

    if (process->cpu_time_done >= process->cpu_burst) {
        scheduler->running_process = NULL;
        printf("[t=%2d] FINISH  %s (PID %d)\n", scheduler->clock, process->name, process->pid);
        terminate_process(scheduler, process, false);
    } else if (process_has_io(process) && process->cpu_time_done == process->io_start_time) {
        scheduler->running_process = NULL;
        process->state = STATE_WAITING;
        process->io_time_left = process->io_duration;
        queue_push(&scheduler->waiting_queue, process);
        printf("[t=%2d] I/O START %s (PID %d) for %d ticks\n",
               scheduler->clock, process->name, process->pid, process->io_duration);
    }
}

void run_simulation(Scheduler *scheduler, PCBTable *table, int process_count,
                           const KillEvent kill_events[], int kill_count)
{
    printf("\n--- Execution timeline ---\n");

    while (scheduler->terminated_count < process_count) {
        for (int event_index = 0; event_index < kill_count; event_index++) {
            if (kill_events[event_index].kill_time == scheduler->clock) {
                apply_kill(scheduler, table, kill_events[event_index].pid);
            }
        }

        if (scheduler->running_process == NULL && !queue_is_empty(&scheduler->ready_queue)) {
            scheduler->running_process = queue_pop(&scheduler->ready_queue);
            scheduler->running_process->state = STATE_RUNNING;
        }

        if (scheduler->terminated_count == process_count) {
            break;
        }

        if (scheduler->running_process != NULL) {
            printf("[t=%2d] RUNNING %s (PID %d)\n", scheduler->clock,
                   scheduler->running_process->name, scheduler->running_process->pid);
            scheduler->running_process->cpu_time_done++;
        } 
        else {
            printf("[t=%2d] CPU idle\n", scheduler->clock);
        }
        #ifdef _WIN32
        Sleep(TICK_DELAY_SECONDS * 1000);
        #else
        sleep(TICK_DELAY_SECONDS);
        #endif
        scheduler->clock++;

        advance_io(scheduler);
        update_running_process(scheduler);
    }
}

void print_results(Scheduler *scheduler, int process_count)
{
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


int main(void)
{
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