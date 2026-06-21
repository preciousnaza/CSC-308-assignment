#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

int main() {
    key_t key = 1234;

    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);

    if (shmid < 0) {
        printf("Shared memory creation failed\n");
        return 1;
    }

    char *shared_memory = (char *) shmat(shmid, NULL, 0);

    if (shared_memory == (char *) -1) {
        printf("Shared memory attachment failed\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid == 0) {
        strcpy(shared_memory, "Hello from Child Process");
        printf("Child wrote: %s\n", shared_memory);
    } else {
        wait(NULL);
        printf("Parent read: %s\n", shared_memory);
    }

    shmdt(shared_memory);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}