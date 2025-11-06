#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>

int main(){
    pid_t pid = fork();

    if(pid >0){
        printf("I am the parent, my child's pid is %d\n", pid);
        wait(NULL);
        printf("My child is finished. Exiting... \n");
    }
    else if(pid ==0){
        printf("I am the child, my pid is %d\n",getpid());
        exit(0);
    }
    return 0;
}