#include <stdio.h>
#include <stdbool.h>
#include "scheduler.h"
#include "hash_table.h"
#include "queue.h"
#include "process.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

void scheduler_init(Scheduler *scheduler){
    queue_init(&scheduler->ready_queue);
    queue_init(&scheduler->waiting_queue);
    queue_init(&scheduler->terminated_queue);
    scheduler->running_process = NULL;
    scheduler->clock = 0;
    scheduler->terminated_count = 0;
}

static void terminate_process(Scheduler *scheduler, PCB *process, bool killed){
    process->state = STATE_TERMINATED;
    process->was_killed = killed;
    process->completion_time = scheduler->clock;
    queue_push(&scheduler->terminated_queue, process);
    scheduler->terminated_count++;
}

// A kill is applied at the start of its tick, wherever the process is
static void apply_kill(Scheduler *scheduler, PCBTable *table, int pid){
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
static void advance_io(Scheduler *scheduler){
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
static void update_running_process(Scheduler *scheduler){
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
                           const KillEvent kill_events[], int kill_count){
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
