#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/ipc.h>
#include<sys/shm.h>
#include<sys/wait.h>

struct shared_data{
    char data;
    int ready;
};

int main(){
    key_t key = 4321;
    int shmid;
    struct shared_data* shared_memo;

    shmid = shmget(key,1024,0666|IPC_CREAT);

    shared_memo = (struct shared_data*) shmat(shmid,NULL,0);

    shared_memo->ready = 0;
    char buffer;

    pid_t pid = fork();

    if(pid>0){
        printf("Parent sending:");
        scanf("%c", &shared_memo->data);
        shared_memo->ready=1;

        while(shared_memo->ready==1){
            sleep(1);
        }

        printf("Parent recieved reply: '%c'\n",shared_memo->data);
        wait(NULL);

        shmdt(shared_memo);
        shmctl(shmid,IPC_RMID,NULL);
    }
    else if(pid==0){
        shared_memo = (struct shared_data*)shmat(shmid,NULL,0);

        while(shared_memo->ready == 0){
            sleep(1);
        }

        printf("Child recieved: '%c' sending next letter\n",shared_memo->data);
        shared_memo->data += 1;
        shared_memo->ready = 0;
        shmdt(shared_memo);
        exit(0);
    }
    else{
        perror("fork error");
    }
    return 0;    
}
