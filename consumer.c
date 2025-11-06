#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
#include<fcntl.h>
#include<string.h>

int main(){
    int fd1,bytes_read;
    char buffer[1024];
    fd1 = open("/tmp/test_fifo",O_RDONLY);
    bytes_read = read(fd1, buffer, 1024);
    buffer[bytes_read] = '\0';
    printf("Message recieved: %s\n",buffer);
    close(fd1);
    return 0;
}