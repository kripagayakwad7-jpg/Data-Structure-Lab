#include <stdio.h>

int main() {
    int a[100], n, key, low, high, mid;
    
    // Step 1: Input size
    printf("Enter number of elements: ");
    scanf("%d", &n);

    // Step 2: Input sorted elements
    printf("Enter %d sorted elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    // Step 3: Input element to search
    printf("Enter the element to search: ");
    scanf("%d", &key);

    // Step 4: Initialize
    low = 0;
    high = n - 1;

    // Step 5: Binary search loop
    while (low <= high) {
        mid = (low + high) / 2;

        if (a[mid] == key) {
            printf("Element found at index %d\n", mid);
            return 0;
        } else if (key < a[mid]) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    // Step 6: Not found
    printf("Element not found\n");

    return 0;
}