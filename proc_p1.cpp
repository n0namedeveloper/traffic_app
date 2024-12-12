#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int pipeR1;
FILE  *source;
char buff[150];

void p1function(int signum){//funkcia na zapisanie zo suboru do pipe R1
    if(fgets(buff,150,source)==NULL);
    printf("P1 nacital: %s\n",buff);
    write(pipeR1,buff,strlen(buff));
}

void end(int signum){ //funkcia, ktora ukonci proces
    printf("proces p1 sa vypina\n");
    fclose(source);
    exit(EXIT_SUCCESS);
}

int main (int argc, char *argv[]) { 

    pipeR1=atoi(argv[1]);
    source=fopen("p1.txt","r");
    printf("Proces P1 bezi\n");
    signal(SIGUSR1,p1function); //caka na sigusr1, ak pride takyto signal tak nacitava a zapisuje
    signal(SIGUSR2,end);  //caka na sigusr2, ukonci proces
    kill(getppid(),SIGUSR1); //odosiela rodicovi signal
    while(1)sleep(2);//cyklus, aby nedoslo k ukonceniu procesu
    fclose(source);
    return 0;
 }