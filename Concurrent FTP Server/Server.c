// Server Application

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

void sendFileToClient(int ClientSocket,char * Filename)
{
    int fd = 0;
    struct stat sobj;
    char Buffer[1024];
    int BytesRead = 0;
    char Header[64] = {'\0'};

    printf("File Name is : %s : %ld\n",Filename,strlen(Filename));

    fd = open(Filename,O_RDONLY);

    // Unable to open file
    if(fd < 0)
    {   
        printf("Unable to open file\n");
        // Send error message to client
        write(ClientSocket,"ERR\n",4);

        return;
    }

    stat(Filename,&sobj);

    // Header : "OK 1700"
    snprintf(Header,sizeof(Header),"OK %ld\n",(long)sobj.st_size);

    // Write header to client
    write(ClientSocket,Header,strlen(Header));

    // Send actual file contents
    while((BytesRead = read(fd,Buffer,sizeof(Buffer))) > 0)
    {
        // Send the data to client
        write(ClientSocket,Buffer,BytesRead);
    }
    
    close(fd);
}


///////////////////////////////////////////////////////
//
//  Commandline Argument Application
//  1st Argument : Port Number
//  ./server9000
//   argv[0]     argv[1]
//
///////////////////////////////////////////////////////

int main(int argc, char *argv[])
{
    int ServerSocket = 0;
    int ClientSocket = 0;
    int Port = 0;
    int iRet = 0;

    char FileName[50] = {'\0'};

    __pid_t pid = 0;

    struct sockaddr_in ServerAddr;
    struct sockaddr_in ClientAddr;

    socklen_t Addrlen = sizeof(ClientAddr);

    if ((argc < 2) || (argc > 2))
    {
        printf("Unable to processed as invaild number of arguments\n");
        printf("Please provide the port Number\n");

        return -1;
    }

    // Port number of server
    Port = atoi(argv[1]);

    ////////////////////////////////////////////////////////////
    //  Step 1 : Create TCP Socket
    ////////////////////////////////////////////////////////////

    ServerSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (ServerSocket < 0)
    {
        printf("Unable to create socket\n");
        return -1;
    }

    ////////////////////////////////////////////////////////////
    //  Step 2 : Bind socket to IP and Port
    ////////////////////////////////////////////////////////////

    memset(&ServerAddr, 0, sizeof(ServerAddr));

    // Initialise the structure
    ServerAddr.sin_family = AF_INET;
    ServerAddr.sin_port = htons(Port);
    ServerAddr.sin_addr.s_addr = INADDR_ANY;

    iRet = bind(ServerSocket, (struct sockaddr *)&ServerAddr, sizeof(ServerAddr));

    if (iRet == -1)
    {
        printf("Unable to bind\n");

        close(ServerSocket);
        return -1;
    }

    ////////////////////////////////////////////////////////////
    //  Step 3 : Listen for client connections
    ////////////////////////////////////////////////////////////

    iRet = listen(ServerSocket, 11);

    if (iRet == -1)
    {
        printf("Server unable to listen the request\n");

        close(ServerSocket);
        return -1;
    }

    printf("Server is running on port number : %d\n", Port);

    ////////////////////////////////////////////////////////////
    //  Loop which accepts client request continiously
    ////////////////////////////////////////////////////////////

    // Loop to accept muliple client requests
    while(1)
    {
        ////////////////////////////////////////////////////////////
        //  Step 4 : Accpet the Client Request
        ////////////////////////////////////////////////////////////

        memset(&ClientAddr, 0, sizeof(ClientAddr));

        printf("Server is waiting for client request\n");

        ClientSocket = accept(ServerSocket, (struct sockaddr *)&ClientAddr, &Addrlen);

        if (ClientSocket < 0)
        {
            printf("Unable to accept client request\n");

            continue; // Used for which
        }

        // Convert Internet number in IN to ASCII representation. The return value
        // is a pointer to an internal array containing the string.

        printf("Client gets connceted : %s\n", inet_ntoa(ClientAddr.sin_addr));

        ////////////////////////////////////////////////////////////
        //  Step 5 : Create new process to handle client request
        ////////////////////////////////////////////////////////////

        pid = fork();

        if (pid < 0)
        {
            printf("Unable to create a new process for client request\n");

            close(ClientSocket);

            continue;
        }

        // New process gets created for client
        if (pid == 0)
        {
            printf("New process is created for client request\n");

            close(ServerSocket);

            iRet = read(ClientSocket,FileName,sizeof(FileName));

            printf("Requested file by client : %s\n",FileName);

            FileName[strcspn(FileName,"\r\n")] = '\0';

            sendFileToClient(ClientSocket,FileName);

            close(ClientSocket);

            printf("File transfer done & Client discounnected\n");

            exit(0);  // Kill the child process

        }// End of if (fork)
        else                // Parent process (Sever)
        {
            close(ClientSocket);
        }// End of else
    } // End of while

    close(ServerSocket);

    return 0;
} // End of main