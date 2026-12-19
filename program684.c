// Client application

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/socket.h>
#include<sys/stat.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<stdbool.h>

////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Commandline argument Application
//  1st Argument : IP address
//  2nd Argument : Port number
//  3rd Argument : Target file name
//  4th Argument : New file name
//
//  ./Client    127.0.0.1   9000    Demo.txt    A.txt
//  argv[0]     argv[1]     argv[2] argv[3]     argv[4]
//
//  argc[5]
//
////////////////////////////////////////////////////////////////////////////////////////////////////

int main(int argc,char *argv[])
{
    int Port = 0;                   // argv[2]
    int Sock = 0;
    int iRet = 0;
    
    char *ip = NULL;                // argv[1]
    char *Filename = NULL;          // argv[3]
    char *OutFilename = NULL;       // argv[4]

    struct sockaddr_in ServerAddr;
    

    if((argc < 5) || (argc > 5))
    {
        printf("Unable to proceed as invalid number of arguments\n");

        printf("PLease provide below argumets : \n");

        printf("1st Argument : IP address\n2nd Argument : Port number\n3rd Argument : Target file name\n4th Argument : New file name");

        return -1;
    }

    ip = argv[1];
    Port = atoi(argv[2]);
    Filename = argv[3];
    OutFilename = argv[4];

    ///////////////////////////////////////////////////////////////////////////////////////////////
    //
    //  Step 1 : Create TCP Socket
    //
    ///////////////////////////////////////////////////////////////////////////////////////////////

    Sock = socket(AF_INET,SOCK_STREAM,0);

    if(Sock < 0)
    {
        printf("Unable to create Client socket\n");
        return -1;
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////
    //
    //  Step 2 : Connect with server
    //
    ///////////////////////////////////////////////////////////////////////////////////////////////

    memset(&ServerAddr,0,sizeof(ServerAddr));

    ServerAddr.sin_family = AF_INET;
    ServerAddr.sin_port = htons(Port);

    // Convert the IP address into binary format

    inet_pton(AF_INET,ip,&ServerAddr.sin_addr);

    iRet = connect(Sock,(struct sockaddr *)&ServerAddr,sizeof(ServerAddr));

    if(iRet == -1)
    {
        printf("Unable to connect with server\n");

        close(Sock);

        return -1;
    }
    
    // Sending file name to server
    write(Sock,Filename,strlen(Filename));

    return 0;
}   // End of main