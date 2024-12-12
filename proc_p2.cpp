#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int pipeR1;
FILE  *source;
char buff[150];

void p2function(int signum){//funkcia na zapisanie zo suboru do pipe R2
    fgets(buff,150,source);
    printf("P2 nacital: %s\n",buff);
    write(pipeR1,buff,strlen(buff));
}

void end(int signum){ //funkcia, ktora ukonci proces
    printf("proces p2 sa vypina\n");
    fclose(source);
    exit(EXIT_SUCCESS);
}


int main (int argc, char *argv[]) { 

    pipeR1=atoi(argv[1]);
    source=fopen("p2.txt","r");
    printf("Proces P2 bezi\n");
    signal(SIGUSR1,p2function); //caka na sigusr1, ak pride takyto signal tak nacitava a zapisuje
    signal(SIGUSR2,end); //caka na sigusr2, ukonci proces
    kill(getppid(),SIGUSR1); //odosiela rodicovi signal
    while(1)sleep(2); //cyklus, aby nedoslo k ukonceniu procesu
    fclose(source);
    return 0;
 }