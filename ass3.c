#include <stdio.h>
#include <limits.h>

struct Process {
    int pid, at, bt, rt, ct, tat, wt;
};

// Function for SRTF (Preemptive SJF)
void SRTF(struct Process p[], int n) {
    int completed = 0, t = 0, min_rt, idx;
    float avgWT = 0, avgTAT = 0;

    for (int i = 0; i < n; i++)
        p[i].rt = p[i].bt;

    while (completed != n) {
        min_rt = INT_MAX;
        idx = -1;

        for (int i = 0; i < n; i++) {
            if (p[i].at <= t && p[i].rt > 0 && p[i].rt < min_rt) {
                min_rt = p[i].rt;
                idx = i;
            }
        }

        if (idx != -1) {
            p[idx].rt--;
            if (p[idx].rt == 0) {
                completed++;
                p[idx].ct = t + 1;
                p[idx].tat = p[idx].ct - p[idx].at;
                p[idx].wt = p[idx].tat - p[idx].bt;
                avgWT += p[idx].wt;
                avgTAT += p[idx].tat;
            }
        }
        t++;
    }

    printf("\n--- Shortest Remaining Time First (SRTF) ---\n");
    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);

    printf("Average TAT = %.2f\n", avgTAT / n);
    printf("Average WT  = %.2f\n", avgWT / n);
}

// Function for Round Robin
void RoundRobin(struct Process p[], int n, int tq) {
    int rem_bt[n], t = 0, done;
    float avgWT = 0, avgTAT = 0;

    for (int i = 0; i < n; i++)
        rem_bt[i] = p[i].bt;

    do {
        done = 1;
        for (int i = 0; i < n; i++) {
            if (p[i].at <= t && rem_bt[i] > 0) {
                done = 0;
                if (rem_bt[i] > tq) {
                    t += tq;
                    rem_bt[i] -= tq;
                } else {
                    t += rem_bt[i];
                    p[i].ct = t;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                    avgWT += p[i].wt;
                    avgTAT += p[i].tat;
                    rem_bt[i] = 0;
                }
            }
        }
    } while (!done);

    printf("\n--- Round Robin (Time Quantum = %d) ---\n", tq);
    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);

    printf("Average TAT = %.2f\n", avgTAT / n);
    printf("Average WT  = %.2f\n", avgWT / n);
}

int main() {
    int n, tq;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time and Burst Time for Process P%d: ", i + 1);
        scanf("%d %d", &p[i].at, &p[i].bt);
    }

    printf("Enter Time Quantum for Round Robin: ");
    scanf("%d", &tq);

    SRTF(p, n);
    RoundRobin(p, n, tq);

    return 0;
}
