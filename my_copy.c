#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>

int main(int argc, char* argv[]){
    int fd1,fd2;
    char c;
    if(argc < 3){
        printf("Usgae: exec file1 file2");
    }
    fd1 = open(argv[1],O_RDONLY,0644);
    fd2 = open(argv[2],O_WRONLY|O_CREAT, 0644);
    while(read(fd1,&c,1)==1){
        write(fd2,&c,1);
    }
    printf("copied\n");
}