#include <stdio.h>

// Linear Search - Iterative
int linearIterative(int arr[], int n, int search) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == search)
            return i;
    }
    return -1;
}

// Linear Search - Recursive
int linearRecursive(int arr[], int n, int search, int index) {
    if (index >= n) //base case for recursion
        return -1;
    if (arr[index] == search) 
        return index;
    return linearRecursive(arr, n, search, index + 1); 
}

// Binary Search - Iterative
int binaryIterative(int arr[], int n, int search) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;

        if (arr[mid] == search)
            return mid;
        else if (arr[mid] < search)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// Binary Search - Recursive
int binaryRecursive(int arr[], int low, int high, int search) {
    if (low > high)
        return -1;

    int mid = (low + high) / 2;
    if (arr[mid] == search)
        return mid;
    else if (arr[mid] < search)
        return binaryRecursive(arr, mid + 1, high, search);
    else
        return binaryRecursive(arr, low, mid - 1, search);
}

// Main
int main() {
    int choice, n, search;
    int arr[100];

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter %d elements (sorted for binary search):\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Enter the element to search: ");
    scanf("%d", &search);

    printf("\nChoose search method:\n");
    printf("1. Iterative Linear Search\n");
    printf("2. Recursive Linear Search\n");
    printf("3. Iterative Binary Search\n");
    printf("4. Recursive Binary Search\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    int result;
    switch (choice) {
        case 1:
            result = linearIterative(arr, n, search);
            break;

        case 2: // Modified: direct inline call and output
            result = linearRecursive(arr, n, search, 0);
            break;

        case 3:
            result = binaryIterative(arr, n, search);
            break;

        case 4:
            result = binaryRecursive(arr, 0, n - 1, search);
            break;

        default:
            printf("Invalid choice\n");
            return 1;
    }

    if (result != -1)
        printf("Element found at index: %d\n", result);
    else
        printf("Element not found in array\n");

    return 0;
}
