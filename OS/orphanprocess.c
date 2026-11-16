#include<sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main(){
    int pid = fork();

    if(pid > 0){
        printf("parent  process id %d \n", getpid());
        printf("chld process id %d\n", pid);
    }

    else if(pid==0){
        sleep(10);
        printf("Child process id %d\n", getpid());
        printf("Parent process id %d\n", getpid());
    }

    return 0; 
}