#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

// Bubble Sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Merge Function for Merge Sort
void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

// Merge Sort
void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n], arr_copy[n];
    printf("Enter elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        arr_copy[i] = arr[i];
    }

    pid_t pid = fork();

    if (pid == 0) {
        // Child Process
        printf("\nChild Process (PID: %d, PPID: %d)\n", getpid(), getppid());
        printf("Child performing Merge Sort...\n");
        mergeSort(arr, 0, n - 1);
        printf("Child Sorted Array (Merge Sort): ");
        for (int i = 0; i < n; i++) printf("%d ", arr[i]);
        printf("\nChild exiting...\n");
        exit(0);

    } else if (pid > 0) {
        // Parent Process
        wait(NULL);
        printf("\nParent Process (PID: %d)\n", getpid());
        printf("Parent performing Bubble Sort...\n");
        bubbleSort(arr_copy, n);
        printf("Parent Sorted Array (Bubble Sort): ");
        for (int i = 0; i < n; i++) printf("%d ", arr_copy[i]);
        printf("\nParent: Child process has completed.\n");

    } else {
        printf("Fork failed!\n");
    }

    return 0;
}
