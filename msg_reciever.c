#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/ipc.h>
#include<sys/msg.h>

typedef struct msg_buffer{
    long int msg_type;
    char msg_text[100];
}msg_buffer;

int isPallindrome(char *s){
    int len = strlen(s);
    for(int i=0;i<len/2;i++){
        if(s[i]!=s[len-i-1]){
            return 0;
        }
    }
    return 1;
}

int main(){
    key_t key = 1234;
    msg_buffer msg;
    int msqid;
    msqid = msgget(key, 0666|IPC_CREAT);

    msgrcv(msqid,&msg,100,1,0);
    printf("Message recieved: %s\n",msg.msg_text);

    if(isPallindrome(msg.msg_text) == 1){
        printf("Pallidrom\n");
    }
    else{
        printf("Not Pallidrom\n");
    }
    msgctl(msqid,IPC_RMID,NULL);
    return 0;

}