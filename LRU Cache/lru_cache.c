#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VALUE_LENGTH 64
#define COMMAND_LENGTH 16
#define HASH_BUCKET_COUNT 2003


// Doubly linked list node: head side = MRU, tail side = LRU
typedef struct QueueNode {
    int key;
    char data[MAX_VALUE_LENGTH];
    struct QueueNode *previous;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head;
    QueueNode *tail;
    int size;
} Queue;

//One entry of the hash map: key -> queue node (separate chaining).
typedef struct MapEntry {
    int key;
    QueueNode *node;
    struct MapEntry *next;
} MapEntry;

typedef struct {
    MapEntry *buckets[HASH_BUCKET_COUNT];
} HashMap;

typedef struct {
    int capacity;
    Queue queue;
    HashMap map;
} LRUCache;


static int computeBucketIndex(int key){
    return (int)((unsigned int)key % HASH_BUCKET_COUNT);
}

static MapEntry *findMapEntry(const HashMap *map, int key){
    MapEntry *current = map->buckets[computeBucketIndex(key)];

    while (current != NULL && current->key != key) {
        current = current->next;
    }
    return current;
}

static void insertMapEntry(HashMap *map, int key, QueueNode *node){
    int bucketIndex = computeBucketIndex(key);
    MapEntry *entry = malloc(sizeof(MapEntry));

    if (entry == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }
    entry->key = key;
    entry->node = node;
    entry->next = map->buckets[bucketIndex];
    map->buckets[bucketIndex] = entry;
}

static void removeMapEntry(HashMap *map, int key){
    MapEntry **link = &map->buckets[computeBucketIndex(key)];

    while (*link != NULL && (*link)->key != key) {
        link = &(*link)->next;
    }
    if (*link != NULL) {
        MapEntry *entryToRemove = *link;
        *link = entryToRemove->next;
        free(entryToRemove);
    }
}

static void freeAllMapEntries(HashMap *map){
    for(int index = 0 ; index < HASH_BUCKET_COUNT ; index++) {
        MapEntry *current = map->buckets[index];
        while (current != NULL) {
            MapEntry *nextEntry = current->next;
            free(current);
            current = nextEntry;
        }
        map->buckets[index] = NULL;
    }
}


static QueueNode *createQueueNode(int key, const char *data){
    QueueNode *node = malloc(sizeof(QueueNode));

    if (node == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }
    node->key = key;
    strncpy(node->data, data, MAX_VALUE_LENGTH - 1);
    node->data[MAX_VALUE_LENGTH - 1] = '\0';
    node->previous = NULL;
    node->next = NULL;
    return node;
}

static void insertNodeAtFront(Queue *queue, QueueNode *node){
    node->previous = NULL;
    node->next = queue->head;

    if (queue->head != NULL) {
        queue->head->previous = node;
    }
    queue->head = node;

    if (queue->tail == NULL) {
        queue->tail = node;
    }
    queue->size++;
}

static void detachNode(Queue *queue, QueueNode *node){
    if (node->previous != NULL) {
        node->previous->next = node->next;
    } else {
        queue->head = node->next;
    }

    if (node->next != NULL) {
        node->next->previous = node->previous;
    } else {
        queue->tail = node->previous;
    }

    node->previous = NULL;
    node->next = NULL;
    queue->size--;
}

static void moveNodeToFront(Queue *queue, QueueNode *node){
    if (queue->head == node) {
        return;
    }
    detachNode(queue, node);
    insertNodeAtFront(queue, node);
}

static void freeAllQueueNodes(Queue *queue){
    QueueNode *current = queue->head;

    while (current != NULL) {
        QueueNode *nextNode = current->next;
        free(current);
        current = nextNode;
    }
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;
}


static LRUCache *createCache(int capacity){
    LRUCache *cache = calloc(1, sizeof(LRUCache));

    if (cache == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }
    cache->capacity = capacity;
    return cache;
}

static void evictLeastRecentlyUsed(LRUCache *cache){
    QueueNode *leastRecentNode = cache->queue.tail;

    if (leastRecentNode == NULL) {
        return;
    }
    removeMapEntry(&cache->map, leastRecentNode->key);
    detachNode(&cache->queue, leastRecentNode);
    free(leastRecentNode);
}

static const char *get(LRUCache *cache, int key){
    MapEntry *entry = findMapEntry(&cache->map, key);

    if (entry == NULL) {
        return NULL;
    }
    moveNodeToFront(&cache->queue, entry->node);
    return entry->node->data;
}

static void updateExistingKey(LRUCache *cache, QueueNode *node, const char *value){
    strncpy(node->data, value, MAX_VALUE_LENGTH - 1);
    node->data[MAX_VALUE_LENGTH - 1] = '\0';
    moveNodeToFront(&cache->queue, node);
}

static void insertNewKey(LRUCache *cache, int key, const char *value){
    QueueNode *node;

    if (cache->queue.size >= cache->capacity) {
        evictLeastRecentlyUsed(cache);
    }
    node = createQueueNode(key, value);
    insertNodeAtFront(&cache->queue, node);
    insertMapEntry(&cache->map, key, node);
}

static void put(LRUCache *cache, int key, const char *value){
    MapEntry *entry = findMapEntry(&cache->map, key);

    if (entry != NULL) {
        updateExistingKey(cache, entry->node, value);
    } else {
        insertNewKey(cache, key, value);
    }
}

static void destroyCache(LRUCache *cache){
    freeAllMapEntries(&cache->map);
    freeAllQueueNodes(&cache->queue);
    free(cache);
}


static int skipWhitespace(void){
    int character = getchar();

    while (character != EOF && isspace(character)) {
        character = getchar();
    }
    return character;
}

static int readNextWord(char *buffer, int bufferSize){
    int length = 0;
    int character = skipWhitespace();

    while (character != EOF && !isspace(character)) {
        if (length < bufferSize - 1) {
            buffer[length] = (char)character;
            length++;
        }
        character = getchar();
    }
    buffer[length] = '\0';
    return length > 0;
}


static void handleGetCommand(LRUCache *cache){
    int key;
    const char *value;

    scanf("%d", &key);
    value = get(cache, key);
    printf("%s\n", value != NULL ? value : "NULL");
}

static void handlePutCommand(LRUCache *cache){
    int key;
    char value[MAX_VALUE_LENGTH];

    scanf("%d", &key);
    readNextWord(value, MAX_VALUE_LENGTH);
    put(cache, key, value);
}

static LRUCache *handleCreateCommand(void){
    int capacity;

    scanf("%d", &capacity);
    return createCache(capacity);
}

static void runCommandLoop(void){
    LRUCache *cache = NULL;
    char command[COMMAND_LENGTH];

    while (readNextWord(command, COMMAND_LENGTH) && strcmp(command, "exit") != 0) {
        if (strcmp(command, "createCache") == 0) {
            if (cache != NULL) {
                destroyCache(cache);
            }
            cache = handleCreateCommand();
        } else if (cache == NULL) {
            fprintf(stderr, "Cache not created yet\n");
        } else if (strcmp(command, "put") == 0) {
            handlePutCommand(cache);
        } else if (strcmp(command, "get") == 0) {
            handleGetCommand(cache);
        }
    }

    if (cache != NULL) {
        destroyCache(cache);
    }
}

int main(void){
    runCommandLoop();
    return 0;
}