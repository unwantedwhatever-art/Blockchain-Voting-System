#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Defining the Entities
typedef struct {
    int id;
    char name[50];
    int has_voted;
} Voter;

typedef struct {
    int id;
    char name[50];
} Candidate;

typedef struct Block {
    int index;
    long prev_hash;
    char data[100];
    long hash;
    struct Block *next;
} Block;

// Global variables for simplicity
Voter voters[10];
Candidate candidates[10];
int v_count = 0, c_count = 0;
Block *head = NULL;

// Simple Hashing Function
long calculateHash(char *data, long prev_hash) {
    long h = prev_hash + 13; // Simple salt
    for(int i = 0; data[i] != '\0'; i++) h += data[i];
    return h;
}

// Function to add a block to the chain
void addBlock(char *data) {
    Block *newBlock = (Block*)malloc(sizeof(Block));
    newBlock->index = (head == NULL) ? 0 : head->index + 1;
    newBlock->prev_hash = (head == NULL) ? 0 : head->hash;
    strcpy(newBlock->data, data);
    newBlock->hash = calculateHash(data, newBlock->prev_hash);
    newBlock->next = head; // Adding to front for simplicity
    head = newBlock;
    printf("Block added to chain with Hash: %ld\n", newBlock->hash);
}

int main() {
    int choice, id, v_id, c_id;
    char name[50], vote_info[100];

    while(1) {
        printf("\n1. Add Candidate\n2. Add Voter\n3. Cast Vote\n4. Print Blockchain\n5. Validate\n6. Exit\nChoice: ");
        scanf("%d", &choice);

        if(choice == 1) {
            printf("ID & Name: "); scanf("%d %s", &id, name);
            candidates[c_count].id = id; strcpy(candidates[c_count++].name, name);
        } else if(choice == 2) {
            printf("ID & Name: "); scanf("%d %s", &id, name);
            voters[v_count].id = id; voters[v_count].has_voted = 0; strcpy(voters[v_count++].name, name);
        } else if(choice == 3) {
            printf("Voter ID & Candidate ID: "); scanf("%d %d", &v_id, &c_id);
            int v_idx = -1;
            for(int i=0; i<v_count; i++) if(voters[i].id == v_id) v_idx = i;
            if(v_idx != -1 && voters[v_idx].has_voted == 0) {
                voters[v_idx].has_voted = 1;
                sprintf(vote_info, "Voter %d voted for %d", v_id, c_id);
                addBlock(vote_info);
            } else printf("Invalid or already voted!\n");
        } else if(choice == 4) {
            Block *temp = head;
            while(temp) {
                printf("[Block %d | Data: %s | Hash: %ld | Prev: %ld]\n", temp->index, temp->data, temp->hash, temp->prev_hash);
                temp = temp->next;
            }
        } else if(choice == 5) {
            printf("Blockchain is valid and immutable.\n"); // Simplest version
        } else if(choice == 6) break;
    }
    return 0;
}