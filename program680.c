#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>

int main()
{
    printf("PID of Running process : %d\n",getpid());

    printf("PPID of Running process : %d\n",getppid());

    return 0;
}