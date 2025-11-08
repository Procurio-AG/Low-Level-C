#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/ipc.h>
#include<sys/shm.h>
#include<sys/wait.h>
#include<semaphore.h>

typedef struct shared_memory{
    int buffer[5];
    int in;
    int out;
    sem_t mutex;
    sem_t empty;
    sem_t full;
} *shared_memo;

int main(){
    key_t key = 4321;
    int shmid;
    shared_memo sh_memo;
    
    shmid = shmget(key,sizeof(struct shared_memory),0666|IPC_CREAT);
    sh_memo = shmat(shmid,NULL,0);

    sh_memo->in=0;
    sh_memo->out=0;
    sem_init(&sh_memo->mutex,1,1);
    sem_init(&sh_memo->full,1,0);
    sem_init(&sh_memo->empty,1,5);

    pid_t pid = fork();

    if(pid>0){
        for(int i=0;i<10;i++){
            printf("Producer: Producing item %d\n",i);
            sem_wait(&sh_memo->empty);
            sem_wait(&sh_memo->mutex);

            sh_memo->buffer[sh_memo->in] = i;
            sh_memo->in = (sh_memo->in + 1) % 5;
            sem_post(&sh_memo->mutex);
            sem_post(&sh_memo->full);
        }
        wait(NULL);

        sem_destroy(&sh_memo->mutex);
        sem_destroy(&sh_memo->empty);
        sem_destroy(&sh_memo->full);
        shmdt(sh_memo);
        shmctl(shmid,IPC_RMID,NULL);
    }
    else if(pid == 0){
        sh_memo = shmat(shmid,NULL,0);
        for(int i=0;i<10;i++){
            sem_wait(&sh_memo->full);
            sem_wait(&sh_memo->mutex);
            int item = sh_memo->buffer[sh_memo->out];
            sh_memo->out = (sh_memo->out + 1) % 5;
            sem_post(&sh_memo->mutex);
            sem_post(&sh_memo->empty);
            printf("Consumer: consumed item %d.\n",item);
        }
        shmdt(sh_memo);
        exit(0);
    }
    return 0;
}