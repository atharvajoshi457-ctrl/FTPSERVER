// Server code

#include<stdio.h>       // printf,scanf
#include<stdlib.h>      // malloc,free
#include<string.h>      // memset,memcmp

#include<unistd.h>      // close,write,read
#include<fcntl.h>       // create,unlink

#include<sys/socket.h>  // socket,bind,listen,accept,connect
#include<netinet/in.h>  // sockaddr_in,htons


/*
struct sockaddr
{
    sa_family_t sa_family;
    char sa_data[14];
};

*/
int main()
{
    int ServerSocket = 0;
    int iRet = 0;
    int Port = 11000;
    int ClientSocketFD = 0;

    struct sockaddr_in ServerAddr;

    char * message = "Jay Ganesh from server\n";

    // step 1 : Create TCP Socket
    ServerSocket = socket(AF_INET,SOCK_STREAM,0);

    if(ServerSocket<0)
    {
        printf("Unable to create Socket");
        return -1;
    }

    printf("Socket gets created succesfully with fd : %d\n",ServerSocket);

    // Step 2 : Attach the Socket to IP Address & port number

    // Set memory with 0
    memset(&ServerAddr,0,sizeof(ServerAddr));

    ServerAddr.sin_family = AF_INET;
    ServerAddr.sin_addr.s_addr = INADDR_ANY;
    ServerAddr.sin_port = htons(Port);

    iRet = bind(ServerSocket,(struct sockaddr*)&ServerAddr,sizeof(ServerAddr));

    if(iRet == -1)
    {
        printf("Bind system call failed\n");
        close(ServerSocket);
        return -1;
    }

    printf("Bind opperation with Socket is succesfull\n");

    // step 3 : mark the Socket as a Active socket
    iRet = listen(ServerSocket,11);

    if(iRet == -1)
    {
        printf("Unable to convert socket in listen mode\n");
        return -1;
    }

    printf("Server is live at port %d\n",Port);
    
    // step 4 : Accept new Socket request
    ClientSocketFD = accept(ServerSocket,NULL,NULL);

    if(ClientSocketFD == -1)
    {
        printf("Unable to accept request from client\n");
        return -1;
    }

    printf("Request accepted by server\n");

    // step 5 : send the message to client
    write(ClientSocketFD,message,strlen(message));

    // step 6 : close all resources
    close(ClientSocketFD);
    close(ServerSocket);

    printf("Terminating the server application\n");

    return 0;
}