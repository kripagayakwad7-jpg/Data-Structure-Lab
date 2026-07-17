#include <stdio.h>
#include <stdlib.h>

// Node structure
typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

Node* head = NULL;

// Create a new node
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->prev = newNode->next = NULL;
    return newNode;
}

// Insert at beginning
void insertAtBeginning(int data) {
    Node* newNode = createNode(data);
    if (!head) {
        head = newNode;
        head->next = head->prev = head;
    } else {
        Node* tail = head->prev;
        newNode->next = head;
        newNode->prev = tail;
        tail->next = head->prev = newNode;
        head = newNode;
    }
    printf("Inserted %d at beginning.\n", data);
}

// Insert at end
void insertAtEnd(int data) {
    Node* newNode = createNode(data);
    if (!head) {
        head = newNode;
        head->next = head->prev = head;
    } else {
        Node* tail = head->prev;
        newNode->next = head;
        newNode->prev = tail;
        tail->next = head->prev = newNode;
    }
    printf("Inserted %d at end.\n", data);
}

// Insert at specified position
void insertAtPosition(int data, int pos) {
    if (pos <= 1 || !head) {
        insertAtBeginning(data);
        return;
    }

    Node* temp = head;
    int count = 1;
    while (count < pos - 1 && temp->next != head) {
        temp = temp->next;
        count++;
    }

    Node* newNode = createNode(data);
    newNode->next = temp->next;
    newNode->prev = temp;
    temp->next->prev = newNode;
    temp->next = newNode;
    printf("Inserted %d at position %d.\n", data, pos);
}

// Delete from beginning
void deleteFromBeginning() {
    if (!head) {
        printf("List is empty.\n");
        return;
    }

    int deletedData = head->data;
    if (head->next == head) {
        free(head);
        head = NULL;
    } else {
        Node* tail = head->prev;
        Node* temp = head;
        head = head->next;
        tail->next = head;
        head->prev = tail;
        free(temp);
    }
    printf("Deleted %d from beginning.\n", deletedData);
}

// Delete from end
void deleteFromEnd() {
    if (!head) {
        printf("List is empty.\n");
        return;
    }

    Node* tail = head->prev;
    int deletedData = tail->data;

    if (head->next == head) {
        free(head);
        head = NULL;
    } else {
        Node* newTail = tail->prev;
        newTail->next = head;
        head->prev = newTail;
        free(tail);
    }
    printf("Deleted %d from end.\n", deletedData);
}

// Delete from specified position
void deleteFromPosition(int pos) {
    if (!head) {
        printf("List is empty.\n");
        return;
    }

    if (pos <= 1) {
        deleteFromBeginning();
        return;
    }

    Node* temp = head;
    int count = 1;
    while (count < pos && temp->next != head) {
        temp = temp->next;
        count++;
    }

    if (temp == head) {
        printf("Invalid position.\n");
        return;
    }

    int deletedData = temp->data;
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    free(temp);
    printf("Deleted %d from position %d.\n", deletedData, pos);
}

// Display the list
void display() {
    if (!head) {
        printf("List is empty.\n");
        return;
    }

    Node* temp = head;
    printf("CDLL: ");
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("\n");
}

// Main function
int main() {
    int choice, data, pos;

    while (1) {
        printf("\n--- Circular Doubly Linked List Menu ---\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Delete from Beginning\n");
        printf("5. Delete from End\n");
        printf("6. Delete from Position\n");
        printf("7. Display List\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data: ");
                scanf("%d", &data);
                insertAtBeginning(data);
                break;
            case 2:
                printf("Enter data: ");
                scanf("%d", &data);
                insertAtEnd(data);
                break;
            case 3:
                printf("Enter data and position: ");
                scanf("%d %d", &data, &pos);
                insertAtPosition(data, pos);
                break;
            case 4:
                deleteFromBeginning();
                break;
            case 5:
                deleteFromEnd();
                break;
            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteFromPosition(pos);
                break;
            case 7:
                display();
                break;
            case 8:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}