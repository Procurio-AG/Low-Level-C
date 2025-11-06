#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/ipc.h>
#include<sys/shm.h>
#include<sys/wait.h>
#include<semaphore.h>

typedef struct shared_data{
    char data;
    sem_t parent_turn;
    sem_t child_turn;
}*shared_memo;

int main(){
    int shmid;
    key_t key = 4321;
    shared_memo sh_memo;
    shmid = shmget(key,sizeof(struct shared_data),0666|IPC_CREAT);
    sh_memo = shmat(shmid,NULL,0);
    sem_init(&sh_memo->parent_turn,1,1);
    sem_init(&sh_memo->child_turn,1,0);

    pid_t pid=fork();

    if(pid>0){
        //parent
        //waiting for turn
        sem_wait(&sh_memo->parent_turn);
        printf("Sending alphabet? :");
        scanf("%c", &sh_memo->data);
        sem_post(&sh_memo->child_turn);
        sem_wait(&sh_memo->parent_turn);
        printf("Parent recieved: %c \n",sh_memo->data);
        wait(NULL);

        sem_destroy(&sh_memo->child_turn);
        sem_destroy(&sh_memo->parent_turn);
        shmdt(sh_memo);
        shmctl(shmid,IPC_RMID,NULL);
    }
    else if(pid==0){
        sh_memo = shmat(shmid,NULL,0);
        sem_wait(&sh_memo->child_turn);
        printf("Child recieved: %c , sending next letter\n",sh_memo->data);
        sh_memo->data += 1;
        sem_post(&sh_memo->parent_turn);
        shmdt(sh_memo);
        exit(0);
    }
    else{
        perror("fork error");
    }
    return 0;
}
