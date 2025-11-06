#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>

int main(int argc, char* argv[]){
    int fd1,fd2,bytes_read;
    char buffer[1024];
    if(argc < 3){
        printf("Usgae: exec file1 file2");
    }
    fd1 = open(argv[1],O_RDONLY,0644);
    fd2 = open(argv[2],O_WRONLY|O_CREAT, 0644);
    while((bytes_read = read(fd1,&buffer,1024)) > 0){
        if(write(fd2,&buffer,bytes_read) != bytes_read){
            write(2,"Error writing\n",14);
            close(fd1);
            close(fd2);
        }
    }
    printf("copied\n");
    close(fd1);
    close(fd2);
}