#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
#include<fcntl.h>
#include<string.h>

int main(){
    int fifo_des,fd1;
    fifo_des = mkfifo("/tmp/test_fifo",0666);
    fd1 = open("/tmp/test_fifo",O_WRONLY);
    write(fd1,"hello from producer!!\n",22);
    close(fd1);
    return 0;
}