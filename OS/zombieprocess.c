#include<sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>


int main(void){
    pid_t pid;

    if ((pid = fork()) < 0){
        perror("Fork Failed");
        exit(1);
    }

    else if(pid == 0){
        printf("THe process is %d", getpid());
    }

    else{
        sleep(10);
        printf(" ******parent\n");
        system("ps -axj | tail");

    }
    exit(0);
}