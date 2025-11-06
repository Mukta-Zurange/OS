#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

#define SHM_KEY 1234

int main() {
    int shmid;
    char *str;

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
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

        printf("[Server] Enter message to write in shared memory: ");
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

    return 0;
}

