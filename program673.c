// Client code

#include<stdio.h>       // printf,scanf
#include<stdlib.h>      // malloc,free
#include<string.h>      // memset,memcmp

#include<unistd.h>      // close,write,read
#include<fcntl.h>       // create,unlink

#include<sys/socket.h>  // socket,bind,listen,accept,connect
#include<netinet/in.h>  // sockaddr_in,htons

#include<arpa/inet.h>   // 

int main()
{
    int ServerSocketFD = 0;
    int iRet = 0;
    int Port = 11000;

    struct sockaddr_in ServerAddr;

    char Buffer[1024]={'\0'};

    // step 1 : Create TCP Socket
    ServerSocketFD = socket(AF_INET,SOCK_STREAM,0);

    if(ServerSocketFD < 0)
    {
        printf("Unable to create socket\n");
        return -1;
    }

    printf("Socket gets created Succesfully with fd    : %d\n",ServerSocketFD);

    // step 2 : connect with server

    memset(&ServerAddr,0,sizeof(ServerAddr));

    ServerAddr.sin_family = AF_INET;
    ServerAddr.sin_port = htons(Port);

    // 127.0.0.1 -> binary form
    inet_pton(AF_INET,"127.0.0.1",&ServerAddr.sin_addr);
    
    iRet = connect(ServerSocketFD,(struct sockaddr *)&ServerAddr,sizeof(ServerAddr));

    if(iRet == -1)
    {
        printf("Unable to connect with server \n");
        return -1;
    }

    printf("Client succesfully connected with server\n");
    
    // step 3 : read the data from server
    iRet = read(ServerSocketFD,Buffer,sizeof(Buffer)-1);

    if(iRet <= 0)
    {
        printf("Unable to read the data from server\n");
        return -1;
    }

    printf("Data from server is : %s\n",Buffer);

    // step 4 : close all resources
    close(ServerSocketFD);

    printf("terminating the client application");

    return 0;
}