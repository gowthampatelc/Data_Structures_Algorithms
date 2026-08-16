#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "header.h"

// Creates a new node in dynamic memory
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertAtBeginning(Node** head_ref, int data) {
    Node* newNode = createNode(data);
    newNode->next = *head_ref;
    *head_ref = newNode;
    printf("Inserted %d at the beginning.\n", data);
}

void insertAtEnd(Node** head_ref, int data) {
    Node* newNode = createNode(data);
    if (*head_ref == NULL) {
        *head_ref = newNode;
        printf("Inserted %d at the end.\n", data);
        return;
    }
    Node* temp = *head_ref;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    printf("Inserted %d at the end.\n", data);
}

void insertAtPosition(Node** head_ref, int data, int position) {
    if (position <= 1) {
        insertAtBeginning(head_ref, data);
        return;
    }
    Node* newNode = createNode(data);
    Node* temp = *head_ref;
    
    // Traverse to the node just before the insertion point
    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }
    
    if (temp == NULL) {
        printf("Position %d out of bounds. Inserting at end instead.\n", position);
        free(newNode);
        insertAtEnd(head_ref, data);
        return;
    }
    
    newNode->next = temp->next;
    temp->next = newNode;
    printf("Inserted %d at position %d.\n", data, position);
}

void deleteAtBeginning(Node** head_ref) {
    if (*head_ref == NULL) {
        printf("List is already empty!\n");
        return;
    }
    Node* temp = *head_ref;
    *head_ref = temp->next;
    printf("Deleted %d from the beginning.\n", temp->data);
    free(temp);
}

void deleteAtEnd(Node** head_ref) {
    if (*head_ref == NULL) {
        printf("List is already empty!\n");
        return;
    }
    
    if ((*head_ref)->next == NULL) {
        printf("Deleted %d from the end.\n", (*head_ref)->data);
        free(*head_ref);
        *head_ref = NULL;
        return;
    }
    
    Node* temp = *head_ref;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    printf("Deleted %d from the end.\n", temp->next->data);
    free(temp->next);
    temp->next = NULL;
}

void deleteAtPosition(Node** head_ref, int position) {
    if (*head_ref == NULL) {
        printf("List is empty!\n");
        return;
    }
    
    if (position == 1) {
        deleteAtBeginning(head_ref);
        return;
    }
    
    Node* temp = *head_ref;
    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }
    
    if (temp == NULL || temp->next == NULL) {
        printf("Position %d does not exist!\n", position);
        return;
    }
    
    Node* nodeToDelete = temp->next;
    temp->next = nodeToDelete->next;
    printf("Deleted %d from position %d.\n", nodeToDelete->data, position);
    free(nodeToDelete);
}

bool searchElement(Node* head, int key) {
    Node* temp = head;
    int pos = 1;
    while (temp != NULL) {
        if (temp->data == key) {
            printf("Element %d found at position %d.\n", key, pos);
            return true;
        }
        temp = temp->next;
        pos++;
    }
    printf("Element %d not found in the list.\n", key);
    return false;
}

void traverseList(Node* head) {
    if (head == NULL) {
        printf("The list is empty.\n");
        return;
    }
    Node* temp = head;
    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int getListLength(Node* head) {
    int count = 0;
    Node* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

void freeList(Node** head_ref) {
    Node* current = *head_ref;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    *head_ref = NULL;
}

int main() {
    Node* list = NULL;
    int choice, data, position;

    while (1) {
        printf("\n========== LINKED LIST MENU ==========\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Delete at Beginning\n");
        printf("5. Delete at End\n");
        printf("6. Delete at Position\n");
        printf("7. Search for an Element\n");
        printf("8. Display List\n");
        printf("9. Get List Length\n");
        printf("10. Run Automated Tests (Assertions)\n");
        printf("11. Exit\n");
        printf("======================================\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting...\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                insertAtBeginning(&list, data);
                break;
            case 2:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                insertAtEnd(&list, data);
                break;
            case 3:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                printf("Enter position (1-based index): ");
                scanf("%d", &position);
                insertAtPosition(&list, data, position);
                break;
            case 4:
                deleteAtBeginning(&list);
                break;
            case 5:
                deleteAtEnd(&list);
                break;
            case 6:
                printf("Enter position to delete: ");
                scanf("%d", &position);
                deleteAtPosition(&list, position);
                break;
            case 7:
                printf("Enter element to search: ");
                scanf("%d", &data);
                searchElement(list, data);
                break;
            case 8:
                traverseList(list);
                break;
            case 9:
                printf("Current length of the list: %d\n", getListLength(list));
                break;
            case 10:
                printf("\n--- Running Assertions ---\n");
                run_assertions(); // Calls the function from assertion.c
                break;
            case 11:
                printf("Freeing memory and exiting program. Goodbye!\n");
                freeList(&list);
                exit(0);
            default:
                printf("Invalid choice! Please select a number between 1 and 11.\n");
        }
    }
    return 0;
}