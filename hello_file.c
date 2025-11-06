#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>

int main(){
    int fd;
    char *mystring = "Hello, world!";
    
    fd = open("test.txt",O_WRONLY|O_CREAT, 0644);
    if(fd == -1){
        perror("open failed");
        exit(1);
    }
    lseek(fd,0,SEEK_END);
    write(fd,mystring, strlen(mystring));
    close(fd);
    return 0;
}