#include <stdio.h>

int main() {
    int arr[5] = {5, 3, 4, 1, 2};
    int n = 5;
    int i, j, temp;
    int comparisons = 0, swaps = 0;
    int swapped; // flag to check if swap happened

    printf("Original array: ");
    for (i = 0; i < n; i++) {
        printf("%d", arr[i]);
    }
    printf("\n");

    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                swapped = 1;
            }
        }

        printf("After pass %d: ", i + 1);
        for (int k = 0; k < n; k++) {
            printf("%d", arr[k]);
        }
        printf(" | Comparisons: %d, Swaps: %d\n", comparisons, swaps);

        if (!swapped) {
            printf("No swaps in pass %d — array is sorted early.\n", i + 1);
            break;
        }
    }

    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d", arr[i]);
    }
    printf("\nTotal Comparisons: %d, Total Swaps: %d\n", comparisons, swaps);

    return 0;
}