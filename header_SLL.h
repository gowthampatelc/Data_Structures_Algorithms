#ifndef HEADER_H
#define HEADER_H

#include <stdbool.h>

// Define the Node structure
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Core Linked List Operations
Node* createNode(int data);
void insertAtBeginning(Node** head_ref, int data);
void insertAtEnd(Node** head_ref, int data);
void insertAtPosition(Node** head_ref, int data, int position); // 1-based index

void deleteAtBeginning(Node** head_ref);
void deleteAtEnd(Node** head_ref);
void deleteAtPosition(Node** head_ref, int position);

bool searchElement(Node* head, int key);
void traverseList(Node* head);
int getListLength(Node* head);
void freeList(Node** head_ref);

// Test runner function prototype
void run_assertions();

#endif // HEADER_H