#include <stdio.h>

int main() {
    int a[100], n, key, i, flag = 0;

    // Step 1: Input array size
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    // Step 2: Input array elements
    printf("Enter %d elements:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    // Step 3: Input element to search
    printf("Enter the element to search: ");
    scanf("%d", &key);

    // Step 4: Linear Search logic
    for (i = 0; i < n; i++) {
        if (a[i] == key) {
            flag = 1;
            break;
        }
    }

    // Step 5: Result with curly brackets
    if (flag == 1) {
        printf("Element found at index %d\n", i);
    } else {
        printf("Element not found\n");
    }

    return 0;
}