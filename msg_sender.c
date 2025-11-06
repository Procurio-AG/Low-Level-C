#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/ipc.h>
#include<sys/msg.h>

struct msg_buffer{
    long int msg_type;
    char msg_text[100];
};

int main(){
    typedef struct msg_buffer msg;
    msg message;
    int msqid;
    key_t key=1234;

    msqid = msgget(key, IPC_CREAT | 0666);
    message.msg_type = 1;

    printf("Input number: ");
    fgets(message.msg_text,100,stdin);

    message.msg_text[strcspn(message.msg_text,"\n")] = '\0';

    msgsnd(msqid,&message,strlen(message.msg_text)+1,0);

    printf("Sender msg sent: %s\n", message.msg_text);
    return 0;

}