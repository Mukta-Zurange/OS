#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define SHM_KEY 1234

// ---------------- FIFO Communication ----------------
void fifoCommunication() {
    char sentence[200], result[300];
    int fd1, fd2;

    mkfifo("fifo1", 0666);
    mkfifo("fifo2", 0666);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return;
    }

    // ---------- Parent Process ----------
    if (pid > 0) {
        while (1) {
            printf("\nEnter a sentence (type 'exit' to quit): ");
            fgets(sentence, sizeof(sentence), stdin);
            sentence[strcspn(sentence, "\n")] = '\0';

            fd1 = open("fifo1", O_WRONLY);
            write(fd1, sentence, strlen(sentence) + 1);
            close(fd1);

            if (strcmp(sentence, "exit") == 0)
                break;

            fd2 = open("fifo2", O_RDONLY);
            read(fd2, result, sizeof(result));
            close(fd2);

            printf("Result from child process:\n%s\n", result);
        }

        wait(NULL);  // wait for child process
        unlink("fifo1");
        unlink("fifo2");
    }

    // ---------- Child Process ----------
    else {
        while (1) {
            fd1 = open("fifo1", O_RDONLY);
            read(fd1, sentence, sizeof(sentence));
            close(fd1);

            if (strcmp(sentence, "exit") == 0)
                break;

            // Count characters, words, lines
            int chars = 0, words = 0, lines = 0;
            int in_word = 0;
            for (int i = 0; sentence[i] != '\0'; i++) {
                chars++;
                if (sentence[i] == '\n') lines++;
                if (sentence[i] == ' ' || sentence[i] == '\t' || sentence[i] == '\n')
                    in_word = 0;
                else if (!in_word) {
                    in_word = 1;
                    words++;
                }
            }
            if (chars > 0 && sentence[chars - 1] != '\n') lines++; // last line

            snprintf(result, sizeof(result),
                     "Characters: %d\nWords: %d\nLines: %d\n",
                     chars, words, lines);

            fd2 = open("fifo2", O_WRONLY);
            write(fd2, result, strlen(result) + 1);
            close(fd2);
        }
        exit(0);
    }
}

// ---------------- Shared Memory Communication ----------------
void sharedMemoryCommunication() {
    int shmid;
    char *str;

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return;
    }

    // ---------- Server Process ----------
    if (pid == 0) {
        shmid = shmget(SHM_KEY, 1024, 0666 | IPC_CREAT);
        if (shmid == -1) {
            perror("shmget");
            exit(1);
        }

        str = (char *)shmat(shmid, NULL, 0);
        if (str == (char *)(-1)) {
            perror("shmat");
            exit(1);
        }

        printf("\n[Server] Enter message to write in shared memory: ");
        fgets(str, 1024, stdin);
        str[strcspn(str, "\n")] = '\0';
        printf("[Server] Message written. Client will read now.\n");

        shmdt(str);
        exit(0);
    }

    // ---------- Client Process ----------
    else {
        wait(NULL); // wait for server to finish writing

        shmid = shmget(SHM_KEY, 1024, 0666);
        if (shmid == -1) {
            perror("shmget");
            exit(1);
        }

        str = (char *)shmat(shmid, NULL, 0);
        if (str == (char *)(-1)) {
            perror("shmat");
            exit(1);
        }

        printf("[Client] Message read from shared memory: %s\n", str);

        shmdt(str);
        shmctl(shmid, IPC_RMID, NULL); // remove shared memory
    }
}

// ---------------- Main Menu ----------------
int main() {
    int choice;

    while (1) {
        printf("\n==============================\n");
        printf("   Inter-Process Communication\n");
        printf("==============================\n");
        printf("1. FIFOs (Full Duplex)\n");
        printf("2. Shared Memory (System V)\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                fifoCommunication();
                break;
            case 2:
                sharedMemoryCommunication();
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

