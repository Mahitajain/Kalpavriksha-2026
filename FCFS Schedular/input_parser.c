#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "input_parser.h"
#include "hash_table.h"
#include "queue.h"
#include "process.h"

// Accepts "-" as 0 so the tables in the assignment can be pasted as is.
static bool parse_number(const char *text, int *result){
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

static bool is_kill_keyword(const char *text){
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

void read_input(PCBTable *table, Scheduler *scheduler,PCB *input_order[], int *process_count,KillEvent kill_events[], int *kill_count){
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
