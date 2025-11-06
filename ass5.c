#include <stdio.h>
#include <stdbool.h>

#define MAX_PROCESSES 10
#define MAX_RESOURCES 10

int main() {
    int num_processes, num_resources;
    int allocation[MAX_PROCESSES][MAX_RESOURCES]; // Resources currently allocated to each process
    int max[MAX_PROCESSES][MAX_RESOURCES];        // Maximum resources each process may request
    int available[MAX_RESOURCES];                 // Available resources
    int need[MAX_PROCESSES][MAX_RESOURCES];       // Remaining resources needed by each process
    bool finish[MAX_PROCESSES];                   // Tracks if a process has finished
    int safe_sequence[MAX_PROCESSES];             // Stores the safe sequence

    // Input number of processes and resources
    printf("Enter the number of processes: ");
    scanf("%d", &num_processes);
    printf("Enter the number of resources: ");
    scanf("%d", &num_resources);

    // Input Allocation Matrix
    printf("Enter the Allocation Matrix (%dx%d):\n", num_processes, num_resources);
    for (int i = 0; i < num_processes; ++i) {
        printf("For Process P%d: ", i);
        for (int j = 0; j < num_resources; ++j) {
            scanf("%d", &allocation[i][j]);
        }
    }

    // Input Max Matrix
    printf("Enter the Max Matrix (%dx%d):\n", num_processes, num_resources);
    for (int i = 0; i < num_processes; ++i) {
        printf("For Process P%d: ", i);
        for (int j = 0; j < num_resources; ++j) {
            scanf("%d", &max[i][j]);
        }
    }

    // Input Available Resources
    printf("Enter the Available Resources (%d elements):\n", num_resources);
    for (int i = 0; i < num_resources; ++i) {
        scanf("%d", &available[i]);
    }

    // Calculate Need Matrix
    for (int i = 0; i < num_processes; ++i) {
        for (int j = 0; j < num_resources; ++j) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    // Initialize finish array and work array
    for (int i = 0; i < num_processes; ++i) {
        finish[i] = false;
    }
    int work[MAX_RESOURCES];
    for (int i = 0; i < num_resources; ++i) {
        work[i] = available[i];
    }

    int count = 0; // Number of processes in the safe sequence
    while (count < num_processes) {
        bool found_process = false;
        for (int p = 0; p < num_processes; ++p) {
            if (!finish[p]) {
                bool can_execute = true;
                for (int r = 0; r < num_resources; ++r) {
                    if (need[p][r] > work[r]) {
                        can_execute = false;
                        break;
                    }
                }

                if (can_execute) {
                    // Execute process P, release its resources
                    for (int r = 0; r < num_resources; ++r) {
                        work[r] += allocation[p][r];
                    }
                    safe_sequence[count++] = p;
                    finish[p] = true;
                    found_process = true;
                }
            }
        }

        if (!found_process && count < num_processes) {
            // No process found that can be executed, system is in unsafe state
            break;
        }
    }

    // Output result
    if (count == num_processes) {
        printf("\nSystem is in a SAFE STATE.\nSafe Sequence: ");
        for (int i = 0; i < num_processes; ++i) {
            printf("P%d", safe_sequence[i]);
            if (i < num_processes - 1) {
                printf(" -> ");
            }
        }
        printf("\n");
    } else {
        printf("\nSystem is in an UNSAFE STATE. Deadlock might occur.\n");
    }

    return 0;
}
