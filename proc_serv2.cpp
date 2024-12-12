#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <signal.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

int main (int argc, char *argv[]) { 
    //YUra

    int port = atoi(argv[1]);//Getting port from arguments
    char buff[200];//Buffer for messages
    int sock;

    if((sock = socket(AF_INET, SOCK_DGRAM, 0)) == -1){//Creating socket
        perror("Unable to create socket");
    }
    
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    if (bind(sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) ==-1) {
        perror("Unable to bind socket");
    }
    kill(getppid(), SIGUSR1);

    int fd;
    if((fd = open("serv2.txt", O_CREAT|O_WRONLY|O_TRUNC, 0777))==-1){
        perror("Unable to open or create file serv2.txt");
    }

    for (int i = 0; i < 10; i++) {//recive messages and write them into the file
        recv(sock, buff, 200, 0);
        write(fd, buff, strlen(buff));
        write(fd, "\n", 1);
        printf("%s\n", buff);
    }

    kill(getppid(), SIGUSR2);
    exit(EXIT_SUCCESS);
    return 0;
 }