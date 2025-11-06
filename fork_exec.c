#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>


int main(){
    pid_t pid = fork();

    if(pid >0){
        printf("I am the parent, waiting for child to finish ls\n");
        wait(NULL);
        printf("My child is finished. Exiting... \n");
    }
    else if(pid ==0){
        printf("I am the child, \n");
        execlp("ls","ls","-l",NULL);
        perror("execlp failed\n");
        exit(1);
    }
    return 0;
}