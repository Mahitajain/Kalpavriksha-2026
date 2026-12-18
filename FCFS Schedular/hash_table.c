#include <stdlib.h>
#include "hash_table.h"

static int hash_pid(int pid){
    return pid % HASH_TABLE_SIZE;
}

PCB *table_find(const PCBTable *table, int pid){
    PCB *current = table->buckets[hash_pid(pid)];

    while (current != NULL) {
        if (current->pid == pid) {
            return current;
        }
        current = current->next_in_bucket;
    }
    return NULL;
}

void table_insert(PCBTable *table, PCB *process){
    int bucket_index = hash_pid(process->pid);

    process->next_in_bucket = table->buckets[bucket_index];
    table->buckets[bucket_index] = process;
}

void table_free_all(PCBTable *table){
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
