
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------- Node for both stack & queue ----------
struct Node {
    char name[50];
    struct Node* next;
};

// ---------- Stack (for critical patients) ----------
struct Node* criticalTop = NULL;

// Push to stack
void pushCritical(char* pname) {
    struct Node* newNode = malloc(sizeof(struct Node));
    strcpy(newNode->name, pname);
    newNode->next = criticalTop;
    criticalTop = newNode;
    printf("Critical patient %s added.\n", pname);
}

// Pop from stack
void serveCritical() {
    if (!criticalTop) {
        printf("No critical patients.\n");
        return;
    }
    struct Node* temp = criticalTop;
    printf("Serving CRITICAL patient: %s\n", temp->name);
    criticalTop = criticalTop->next;
    free(temp);
}

// Display stack
void displayCritical() {
    if (!criticalTop) {
        printf("No critical patients.\n");
        return;
    }
    printf("Critical Patients (top first): ");
    for (struct Node* t = criticalTop; t; t = t->next)
        printf("%s -> ", t->name);
    printf("NULL\n");
}

// ---------- Queue (for regular patients) ----------
struct Queue {
    struct Node* front;
    struct Node* rear;
};
struct Queue regularQ = {NULL, NULL};

// Enqueue to queue
void enqueueRegular(char* pname) {
    struct Node* newNode = malloc(sizeof(struct Node));
    strcpy(newNode->name, pname);
    newNode->next = NULL;
    if (!regularQ.rear) {
        regularQ.front = regularQ.rear = newNode;
    } else {
        regularQ.rear->next = newNode;
        regularQ.rear = newNode;
    }
    printf("Regular patient %s added.\n", pname);
}

// Dequeue from queue
void serveRegular() {
    if (!regularQ.front) {
        printf("No regular patients.\n");
        return;
    }
    struct Node* temp = regularQ.front;
    printf("Serving REGULAR patient: %s\n", temp->name);
    regularQ.front = regularQ.front->next;
    if (!regularQ.front) regularQ.rear = NULL; // queue became empty
    free(temp);
}

// Display queue
void displayRegular() {
    if (!regularQ.front) {
        printf("No regular patients.\n");
        return;
    }
    printf("Regular Patients (front to rear): ");
    for (struct Node* t = regularQ.front; t; t = t->next)
        printf("%s -> ", t->name);
    printf("NULL\n");
}

// ---------- Main Menu ----------
int main() {
    int choice;
    char name[50];

    while (1) {
        printf("\n--- Hospital ER Menu ---\n");
        printf("1. Add Critical Patient\n");
        printf("2. Add Regular Patient\n");
        printf("3. Serve Next Patient\n");
        printf("4. Show All Patients\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("Enter patient name: ");
                scanf("%s", name);
                pushCritical(name);
                break;
            case 2:
                printf("Enter patient name: ");
                scanf("%s", name);
                enqueueRegular(name);
                break;
            case 3:
                // Critical patients always served first
                if (criticalTop)
                    serveCritical();
                else
                    serveRegular();
                break;
            case 4:
                printf("\n-- Current Patients --\n");
                displayCritical();
                displayRegular();
                break;
            case 5:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}

📝 Line-by-Line Highlights

struct Node
Holds the patient name and next pointer.
Used for both the stack and the queue.

Critical Patients (Stack)

pushCritical adds a new node at the head (criticalTop).

serveCritical removes from the head, giving LIFO order.

Regular Patients (Queue)

Maintains front and rear pointers inside struct Queue.

enqueueRegular inserts at the rear.

serveRegular removes from the front.

Menu Logic

Add Critical → push onto stack.

Add Regular → enqueue into queue.

Serve Next → always serve critical first (pop stack).
If no critical patients, dequeue from regular queue.

Sample Run
--- Hospital ER Menu ---
1. Add Critical Patient
2. Add Regular Patient
3. Serve Next Patient
4. Show All Patients
5. Exit
Enter choice: 1
Enter patient name: Alice
Critical patient Alice added.

Enter choice: 2
Enter patient name: Bob
Regular patient Bob added.

Enter choice: 3
Serving CRITICAL patient: Alice

Enter choice: 3
Serving REGULAR patient: Bob