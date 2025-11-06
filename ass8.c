#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void sort(int arr[], int n) {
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

void SSTF(int req[], int n, int head) {
    int done[50] = {0}, total = 0, count = 0, pos = head;

    printf("\n--- SSTF Disk Scheduling ---\n");
    printf("Sequence of Head Movement: %d", head);

    while (count < n) {
        int min = 9999, index = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i]) {
                int diff = abs(req[i] - pos);
                if (diff < min) {
                    min = diff;
                    index = i;
                }
            }
        }
        total += abs(req[index] - pos);
        pos = req[index];
        done[index] = 1;
        count++;
        printf(" -> %d", pos);
    }
    printf("\nTotal Head Movement: %d\n", total);
}

void SCAN(int req[], int n, int head, int disk_size) {
    int total = 0;
    int pos = head;
    sort(req, n);

    printf("\n--- SCAN Disk Scheduling ---\n");
    printf("Sequence of Head Movement: %d", head);

    int i;
    for (i = 0; i < n; i++)
        if (req[i] >= head)
            break;

    for (int j = i; j < n; j++) {
        total += abs(req[j] - pos);
        pos = req[j];
        printf(" -> %d", pos);
    }

    if (pos != disk_size - 1) {
        total += abs((disk_size - 1) - pos);
        pos = disk_size - 1;
        printf(" -> %d", pos);
    }

    for (int j = i - 1; j >= 0; j--) {
        total += abs(req[j] - pos);
        pos = req[j];
        printf(" -> %d", pos);
    }

    printf("\nTotal Head Movement: %d\n", total);
}

void CLOOK(int req[], int n, int head) {
    int total = 0;
    int pos = head;
    sort(req, n);

    printf("\n--- C-LOOK Disk Scheduling ---\n");
    printf("Sequence of Head Movement: %d", head);

    int i;
    for (i = 0; i < n; i++)
        if (req[i] >= head)
            break;

    for (int j = i; j < n; j++) {
        total += abs(req[j] - pos);
        pos = req[j];
        printf(" -> %d", pos);
    }

    if (i > 0) {
        total += abs(req[n - 1] - req[0]);
        pos = req[0];
        printf(" -> %d", pos);

        for (int j = 1; j < i; j++) {
            total += abs(req[j] - pos);
            pos = req[j];
            printf(" -> %d", pos);
        }
    }

    printf("\nTotal Head Movement: %d\n", total);
}

int main() {
    int n, head, disk_size, i;
    int req[50];

    printf("Enter number of disk requests: ");
    scanf("%d", &n);

    printf("Enter disk request sequence: ");
    for (i = 0; i < n; i++)
        scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter total disk size (number of cylinders): ");
    scanf("%d", &disk_size);

    SSTF(req, n, head);
    SCAN(req, n, head, disk_size);
    CLOOK(req, n, head);

    return 0;
}
