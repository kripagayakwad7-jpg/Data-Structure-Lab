#include <stdio.h>
#include <string.h>

int main() {
int n;
printf("Enter number of strings: ");
scanf("%d", &n);

char str[n][50], temp[50];  
  
printf("Enter %d strings:\n", n);  
for (int i = 0; i < n; i++) {  
    scanf("%s", str[i]);  
}  
  
printf("\nOriginal List:\n");  
for (int i = 0; i < n; i++) {  
    printf("%s ", str[i]);  
}  
printf("\n\n");  
  
// Selection Sort  
for (int i = 0; i < n - 1; i++) {  
    int min = i;  
    for (int j = i + 1; j < n; j++) {  
        if (strcmp(str[j], str[min]) < 0) {  
            min = j;  
        }  
    }  
      
    // Swap  
    if (min != i) {  
        strcpy(temp, str[i]);  
        strcpy(str[i], str[min]);  
        strcpy(str[min], temp);  
    }  
      
    printf("Pass %d (Smallest = %s): ", i + 1, str[i]);  
    for (int k = 0; k < n; k++) {  
        printf("%s ", str[k]);  
    }  
    printf("\n");  
}  
  
printf("\nSorted List (Alphabetical Order):\n");  
for (int i = 0; i < n; i++) {  
    printf("%s ", str[i]);  
}  
printf("\n");  
  
return 0;

}

