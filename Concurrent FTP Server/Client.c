// Client Application

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>

int ReadLine(int Sock, char*line,int max)
{
    int i = 0;
    char ch = '\0';
    int n = 0;

    while(i < max - 1)
    {
        n = read(Sock,&ch,1);

        if(n<= 0)
        {
            break;
        }

        line[i++] = ch;

        if(ch == '\n')
        {
            break;
        }
        
    }// End of while
    
    return i;
} // End of ReadLine

///////////////////////////////////////////////////////
//
//  Commandline Argument Application
//  1st Argument : IP Address
//  2st Argument : Port nummber
//  3st Argument : Target file name
//  4st Argument : New File name
//
//  ./client    127.0.0.1   9000    Demo.txt    A.txt
//  argv[0]     argv[1]    argv[2]  argv[3]     argv[4]
//
//  argc = 5
//
///////////////////////////////////////////////////////

int main(int argc, char *argv[])
{
    int Sock = 0;
    int Port = 0; // argv[2]
    int iRet = 0;
    int outfd = 0;
    long FileSize = 0;
    long received = 0;
    long remaining = 0;
    int n = 0;
    int toRead = 0;

    char *IP = NULL;          // argv[1]
    char *Filename = NULL;    // argv[3]
    char *OutFilename = NULL; // argv[4]
    char Header[64] = {'\0'};
    char Buffer[1024] = {'\0'};

    struct sockaddr_in ServerAddr;

    if (argc < 5 || argc > 5)
    {
        printf("Unable to proceed as invlid number of arguments\n");
        printf("Please provide below arguments : \n");
        printf("1st Argument : IP Address\n");
        printf("2st Argument : Port nummber\n");
        printf("3st Argument : Target file name\n");
        printf("4st Argument : New File name\n");

        return -1;
    }

    // Store command line argument into the variables
    IP = argv[1];
    Port = atoi(argv[2]);
    Filename = argv[3];
    OutFilename = argv[4];

    ////////////////////////////////////////////////////////////
    //  Step 1 : Create TCP Socket
    ////////////////////////////////////////////////////////////

    Sock = socket(AF_INET,
                  SOCK_STREAM,
                  0);

    if(Sock < 0)
    {
        printf("Unable to create the client socket\n");
        return -1;
    }              

    ////////////////////////////////////////////////////////////
    //  Step 2 : Connect with Servers
    ////////////////////////////////////////////////////////////

    memset(&ServerAddr,0,sizeof(ServerAddr));

    ServerAddr.sin_family = AF_INET;
    ServerAddr.sin_port = htons(Port);

    // Covert th IP address into binary format
    inet_pton(AF_INET,IP,&ServerAddr.sin_addr);

    iRet = connect(Sock,(struct sockaddr*)&ServerAddr,sizeof(ServerAddr));

    if(iRet == -1)
    {
        printf("Unable to conncet with server\n");

        close(Sock);

        return -1;    
    }

    ////////////////////////////////////////////////////////////
    //  Step 3 : Sending file name to server
    ////////////////////////////////////////////////////////////

    write(Sock,Filename,strlen(Filename));
    write(Sock,"\n",1);

    ////////////////////////////////////////////////////////////
    //  Step 4 : Read the header 
    ////////////////////////////////////////////////////////////
    iRet = ReadLine(Sock,Header,sizeof(Header));

    if(iRet <= 0)
    {
        printf("Server gets discounted abnormally\n");
        close(Sock);
        read -1;
    }

    sscanf(Header,"OK %ld",&FileSize);
    printf("File size is : %ld\n",FileSize);

    ////////////////////////////////////////////////////////////
    //  Step 5 : Create new file
    ////////////////////////////////////////////////////////////

    outfd = open(OutFilename,O_CREAT | O_WRONLY | O_TRUNC,0777);

    if(outfd < 0)
    {
        printf("Unable to create dowloaded file\n");
        return -1;
    }

    while (received < FileSize)
    {
        remaining = FileSize - received;

        if(remaining > 1024)
        {
            toRead = 1024;
        }
        else
        {
            toRead = remaining;
        }

        n = read(Sock,Buffer,toRead);

        write(outfd,Buffer,n);

        received = received + n;

    } // End of while

    close(outfd);
    close(Sock);

    if(received == FileSize)
    {
        printf("Download complete....\n");
        return 0;
    }
    else
    {
        printf("Download Failed....\n");
        return -1;
    }
  
    return 0;
} // End of main