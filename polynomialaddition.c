#include <stdio.h>
#include <stdlib.h>

struct Node {
    int coeff;
    int exp;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(int coeff, int exp) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->coeff = coeff;
    newNode->exp = exp;
    newNode->next = NULL;
    return newNode;
}

// Function to insert node at end
struct Node* insertNode(struct Node* head, int coeff, int exp) {
    struct Node* newNode = createNode(coeff, exp);
    if (head == NULL) return newNode;

    struct Node* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
    return head;
}

// Function to add two polynomials
struct Node* addPolynomials(struct Node* p1, struct Node* p2) {
    struct Node* result = NULL;
    struct Node* temp = NULL;

    while (p1 != NULL && p2 != NULL) {
        if (p1->exp > p2->exp) {
            result = insertNode(result, p1->coeff, p1->exp);
            p1 = p1->next;
        }
        else if (p1->exp < p2->exp) {
            result = insertNode(result, p2->coeff, p2->exp);
            p2 = p2->next;
        }
        else {
            int sum = p1->coeff + p2->coeff;
            if (sum != 0) result = insertNode(result, sum, p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
    }

    while (p1 != NULL) {
        result = insertNode(result, p1->coeff, p1->exp);
        p1 = p1->next;
    }

    while (p2 != NULL) {
        result = insertNode(result, p2->coeff, p2->exp);
        p2 = p2->next;
    }

    return result;
}

// Function to display polynomial
void display(struct Node* head) {
    while (head != NULL) {
        printf("%dx^%d", head->coeff, head->exp);
        head = head->next;
        if (head != NULL) printf(" + ");
    }
    printf("\n");
}

int main() {
    struct Node* P = NULL;
    struct Node* Q = NULL;
    struct Node* R = NULL;

    // Example input
    // P(x) = 5x^3 + 4x^2 + 2x^1 + 7
    P = insertNode(P, 5, 3);
    P = insertNode(P, 4, 2);
    P = insertNode(P, 2, 1);
    P = insertNode(P, 7, 0);

    // Q(x) = 3x^3 + 2x^2 + 6
    Q = insertNode(Q, 3, 3);
    Q = insertNode(Q, 2, 2);
    Q = insertNode(Q, 6, 0);

    printf("First Polynomial: ");
    display(P);
    printf("Second Polynomial: ");
    display(Q);

    R = addPolynomials(P, Q);

    printf("Resultant Polynomial: ");
    display(R);

    return 0;
}