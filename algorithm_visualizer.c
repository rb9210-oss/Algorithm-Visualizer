#include <stdio.h>
#include <stdlib.h>

// Node structure
struct DoublyListNode {
    int val;
    struct DoublyListNode* prev;
    struct DoublyListNode* next;
};

// Insert at front
void insertFront(struct DoublyListNode** head, int val) {
    struct DoublyListNode* node = (struct DoublyListNode*)malloc(sizeof(struct DoublyListNode));
    node->val = val;
    node->prev = NULL;
    node->next = *head;

    if (*head != NULL)
        (*head)->prev = node;

    *head = node;
}

// Delete a given node
void deleteNode(struct DoublyListNode** head, struct DoublyListNode* node) {
    if (*head == NULL || node == NULL) return;

    if (*head == node)  // if deleting head
        *head = node->next;

    if (node->next != NULL)
        node->next->prev = node->prev;

    if (node->prev != NULL)
        node->prev->next = node->next;

    free(node);
}

// Print list
void printList(struct DoublyListNode* head) {
    struct DoublyListNode* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->val);
        temp = temp->next;
    }
    printf("\n");
}

// Driver code
int main() {
    struct DoublyListNode* head = NULL;

    insertFront(&head, 10);
    insertFront(&head, 20);
    insertFront(&head, 30);

    printf("List after insertions: ");
    printList(head);  // 30 20 10

    // delete head (30)
    deleteNode(&head, head);
    printf("List after deleting head: ");
    printList(head);  // 20 10

    // delete middle (20)
    deleteNode(&head, head);
    printf("List after deleting middle: ");
    printList(head);  // 10

    // delete last (10)
    deleteNode(&head, head);
    printf("List after deleting last: ");
    printList(head);  // empty list

    return 0;
}
