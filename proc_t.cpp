 #include <stdio.h>
 #include <stdlib.h>
 #include <sys/sem.h>
 #include <sys/shm.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

int main (int argc, char *argv[]) {
    //konvertovanie argumentov na int
    int pipeR2=atoi(argv[1]);
    int semS1=atoi(argv[2]);
    int shmemSM1=atoi(argv[3]);

    char buf[200]; //buffer, do ktoreho sa cita
    char *shmaddr=0;

    //pripojenie zdielanej pamate
    shmaddr = (char*)shmat(shmemSM1, NULL, 0);
    if (shmaddr == (void *)-1) {
        printf("Nepodarilo sa pripojit SM1");
        exit(EXIT_FAILURE);
    }
    else ("pamat pre T pripojena\n");
    
    struct sembuf sb;
    printf("Proces T bezi\n");
    kill(getppid(),SIGUSR1); //odosiela rodicovi signal

    while (1) { //cyklus, ktory cita z pipe R1 a zapisuje do zdielanej pamate, nastavuje semafor na prislusnu hodnotu podla zadania

        sb.sem_num =1;
        sb.sem_op = 1;
        sb.sem_flg = SEM_UNDO;
        if (semop(semS1, &sb, 1) == -1) {
            printf("Nepodarilo sa nastavit semafor");
            exit(EXIT_FAILURE);
        }
        char tmp;
        int i=0;
        while(read(pipeR2,&tmp,1)>0){
            if(tmp=='\n')break;
            else{
                buf[i]=tmp;
                buf[i+1]='\0';
                i++;
            }

        }
        printf("T nacital: %s\n",buf);
        strcpy((char*)shmaddr, buf);

        sb.sem_num =0;
        sb.sem_op = -1;
        sb.sem_flg = SEM_UNDO;
        if (semop(semS1, &sb, 1) == -1) {
            printf("Nepodarilo sa nastavit semafor");
            exit(EXIT_FAILURE);
        }



    }
    return 0;
 }