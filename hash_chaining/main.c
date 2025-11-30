#include <stdio.h>
#include <stdlib.h>
#define SIZE 9

typedef struct ListNode{
    int key;
    struct ListNode * next;
} ListNode;

typedef struct HashTable{
    ListNode * table;
} HashTable;

void init(HashTable * hashTable) {
    hashTable->table = malloc(sizeof(struct ListNode) * SIZE);
    if(hashTable->table == NULL) return;
    for (int i = 0; i < SIZE; ++i) {
        hashTable->table[i].key = -1;
        hashTable->table[i].next = NULL;
    }
}

int hash(int key){
    return key % SIZE;
}

ListNode * createNode(int key){
    ListNode * node = malloc(sizeof(struct ListNode));
    node->key = key;
    node->next = NULL;
    return node;
}

void insert(HashTable * hashTable, int key) {
    int hashCode = hash(key);
    ListNode * head = hashTable->table + hashCode;
    while(head->next) {
        head = head->next;
    }
    head->next = createNode(key);
}

_Bool find(HashTable * hashTable, int key) {
    int hashCode = hash(key);
    ListNode * head = hashTable->table + hashCode;
    while(head->next && head->key != key) {
        head = head->next;
    }
    return head->key == key;
}


int main(void) {
    HashTable hashTable;
    init(&hashTable);
    insert(&hashTable, 10);
    insert(&hashTable, 19);
    insert(&hashTable, 20);

    printf("%d\n", find(&hashTable, 20));
    printf("%d\n", find(&hashTable, 17));
    printf("%d\n", find(&hashTable, 19));
    return 0;
}
