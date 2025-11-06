#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
#include<string.h>


int main(){
    int pfd[2];
    char buffer[100];
    char* message = "Hello child!";
    if(pipe(pfd) == -1){
        perror("pipe failed\n");
        exit(1);
    }
    pid_t pid = fork();
    if(pid >0){
        printf("I am the parent, sending message to child\n");
        close(pfd[0]);
        write(pfd[1],message,strlen(message)+1);
        close(pfd[1]);
        wait(NULL);
        printf("My child is finished. Exiting... \n");
    }
    else if(pid ==0){
        close(pfd[1]);
        printf("I am the child, \n");
        read(pfd[0],buffer,100);
        printf("Recieved message from parent: %s\n",buffer);
        close(pfd[0]);
        exit(0);
    }
    return 0;
}