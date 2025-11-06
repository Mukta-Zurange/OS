#include <stdio.h>

int findLRU(int time[], int n) {
    int i, minimum = time[0], pos = 0;
    for (i = 1; i < n; ++i) {
        if (time[i] < minimum) {
            minimum = time[i];
            pos = i;
        }
    }
    return pos;
}

int main() {
    int n, frames;
    printf("Enter number of pages: ");
    scanf("%d", &n);

    int pages[n];
    printf("Enter page reference string:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames (minimum 3): ");
    scanf("%d", &frames);
    if (frames < 3) {
        printf("Frame size must be at least 3!\n");
        return 0;
    }

    int temp[frames];
    int m, n1, pos, pageFaults, counter, time[10], flag1, flag2;

    for (m = 0; m < frames; m++)
        temp[m] = -1;

    pageFaults = 0;
    pos = 0;

    for (m = 0; m < n; m++) {
        flag1 = 0;
        for (n1 = 0; n1 < frames; n1++) {
            if (temp[n1] == pages[m]) {
                flag1 = 1;
                break;
            }
        }

        if (flag1 == 0) {
            temp[pos] = pages[m];
            pos = (pos + 1) % frames;
            pageFaults++;
        }
    }

    printf("\nFCFS Page Replacement\n");
    printf("Total Page Faults = %d\n", pageFaults);

    for (m = 0; m < frames; m++)
        temp[m] = -1;

    pageFaults = 0;
    counter = 0;

    for (m = 0; m < n; m++) {
        flag1 = flag2 = 0;
        for (n1 = 0; n1 < frames; n1++) {
            if (temp[n1] == pages[m]) {
                counter++;
                time[n1] = counter;
                flag1 = flag2 = 1;
                break;
            }
        }

        if (flag1 == 0) {
            for (n1 = 0; n1 < frames; n1++) {
                if (temp[n1] == -1) {
                    counter++;
                    pageFaults++;
                    temp[n1] = pages[m];
                    time[n1] = counter;
                    flag2 = 1;
                    break;
                }
            }
        }

        if (flag2 == 0) {
            pos = findLRU(time, frames);
            counter++;
            pageFaults++;
            temp[pos] = pages[m];
            time[pos] = counter;
        }
    }

    printf("\nLRU Page Replacement \n");
    printf("Total Page Faults = %d\n", pageFaults);

    for (m = 0; m < frames; m++)
        temp[m] = -1;

    pageFaults = 0;

    for (m = 0; m < n; m++) {
        flag1 = flag2 = 0;

        for (n1 = 0; n1 < frames; n1++) {
            if (temp[n1] == pages[m]) {
                flag1 = flag2 = 1;
                break;
            }
        }

        if (flag1 == 0) {
            for (n1 = 0; n1 < frames; n1++) {
                if (temp[n1] == -1) {
                    pageFaults++;
                    temp[n1] = pages[m];
                    flag2 = 1;
                    break;
                }
            }
        }

        if (flag2 == 0) {
            int future[frames];
            for (int x = 0; x < frames; x++) {
                int found = 0;
                for (int y = m + 1; y < n; y++) {
                    if (temp[x] == pages[y]) {
                        future[x] = y;
                        found = 1;
                        break;
                    }
                }
                if (!found)
                    future[x] = 9999;
            }

            int max = -1;
            for (int x = 0; x < frames; x++) {
                if (future[x] > max) {
                    max = future[x];
                    pos = x;
                }
            }

            temp[pos] = pages[m];
            pageFaults++;
        }
    }

    printf("\nOptimal Page Replacement\n");
    printf("Total Page Faults = %d\n", pageFaults);

    return 0;
}
