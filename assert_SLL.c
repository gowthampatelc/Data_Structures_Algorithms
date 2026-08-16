#include <stdio.h>
#include <assert.h>
#include "header.h"

void run_assertions() {
    Node* head = NULL;

    // 1. Test empty list operations
    assert(getListLength(head) == 0);
    assert(searchElement(head, 10) == false);

    // 2. Test Insertion at Beginning
    insertAtBeginning(&head, 10); // List: 10
    assert(getListLength(head) == 1);
    assert(head->data == 10);
    
    insertAtBeginning(&head, 5);  // List: 5 -> 10
    assert(getListLength(head) == 2);
    assert(head->data == 5);

    // 3. Test Insertion at End
    insertAtEnd(&head, 20);       // List: 5 -> 10 -> 20
    assert(getListLength(head) == 3);
    assert(searchElement(head, 20) == true);
    
    // 4. Test Insertion in Between (at position 2)
    insertAtPosition(&head, 8, 2); // List: 5 -> 8 -> 10 -> 20
    assert(getListLength(head) == 4);
    assert(head->next->data == 8);

    // 5. Test Searching
    assert(searchElement(head, 8) == true);
    assert(searchElement(head, 100) == false); // Does not exist

    // 6. Test Deletion in Between (position 3, which is 10)
    deleteAtPosition(&head, 3);    // List: 5 -> 8 -> 20
    assert(getListLength(head) == 3);
    assert(searchElement(head, 10) == false); // 10 should be gone

    // 7. Test Deletion at Beginning
    deleteAtBeginning(&head);      // List: 8 -> 20
    assert(getListLength(head) == 2);
    assert(head->data == 8);

    // 8. Test Deletion at End
    deleteAtEnd(&head);            // List: 8
    assert(getListLength(head) == 1);
    assert(searchElement(head, 20) == false);
    
    // 9. Clear the remaining list
    deleteAtBeginning(&head);      // List: NULL
    assert(getListLength(head) == 0);
    assert(head == NULL);

    // 10. Memory Cleanup check (though list is already empty, this verifies it handles NULL gracefully)
    freeList(&head);
    assert(head == NULL);

    printf("==========================================\n");
    printf("SUCCESS: All assertions passed perfectly!\n");
    printf("==========================================\n");
}