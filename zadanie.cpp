#include <stdio.h>
#include <unistd.h>
 #include <stdlib.h>
 #include <string.h>
 #include <sys/wait.h>
 #include <sys/sem.h>
 #include <sys/shm.h>


union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
  } arg;

void pokracovanie(int signum){
    printf("pokracujem\n");
}

int main (int argc, char *argv[]) { 
    if(argc!=3)exit(EXIT_FAILURE);
    signal(SIGUSR1, pokracovanie);
    int pidP1, pidP2, pidpr, pidT, pidS, pidD, pidServ1, pidServ2;

    printf("Zadanie bezi\n");

    // vytvorenie pipe R1

    printf("vytvaram ruru R1\n");
    int pipeR1[2];
    if(pipe(pipeR1)!=0){
         perror("Rura R1 nebola vytvorena\n");
         exit(EXIT_FAILURE);
    }

    char pipewriteR1[10];
    memset(pipewriteR1,0,10);
    sprintf(pipewriteR1, "%d", pipeR1[1]);


    //vytvaranie a spustenie procesu P1
    printf("vytvaram proces P1\n");
    pidP1=fork();
    if(pidP1==0){
        printf("Fork P1 vytvoreny\n");
        if(execl("proc_p1","proc_p1",pipewriteR1,(char*)NULL)<0){
            perror("Nepodarilo sa spustit proces P1\n");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    if(pidP1<0){
        perror("Fork pre P1 sa nepodaril\n");
        exit(EXIT_FAILURE);
    }

    pause();

    //vytvaranie a spustanie P2
    printf("vytvaram proces P2\n");
    pidP2=fork();
    if(pidP2==0){
        printf("Fork P2 vytvoreny\n");
        if(execl("proc_p2","proc_p2",pipewriteR1,(char*)NULL)<0){
            perror("Nepodarilo sa spustit proces P2\n");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    if(pidP2<0){
        perror("Fork pre P2 sa nepodaril\n");
        exit(EXIT_FAILURE);
    }
    pause();

    //vytvaranie rury R2
    printf("vytvaram ruru R2\n");
    int pipeR2[2];
    if(pipe(pipeR2)!=0){
         perror("Rura R2 nebola vytvorena\n");
         exit(EXIT_FAILURE);
    }

    //konvertovanie int premennych na string, aby ich bolo mozne odoslat v argumentoch
    char pipereadR1[10];
    memset(pipereadR1,0,10);
    sprintf(pipereadR1, "%d", pipeR1[0]);

    char pipewriteR2[10];
    memset(pipewriteR2,0,10);
    sprintf(pipewriteR2, "%d", pipeR2[1]);

    char P1char[10];
    memset(P1char,0,10);
    sprintf(P1char, "%d", pidP1);

    char P2char[10];
    memset(P2char,0,10);
    sprintf(P2char, "%d", pidP2);

    //vytvaranie a spustenie procesu Pr
    printf("vytvaram proces pr\n");
    pidpr=fork();
    if(pidpr==0){
        printf("Fork pr vytvoreny\n");
        if(execl("proc_pr","proc_pr",P1char,P2char,pipereadR1,pipewriteR2,NULL)==-1){
            perror("Nepodarilo sa spustit proces pr\n");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    if(pidpr<0){
        perror("Fork pre pr sa nepodaril\n");
        exit(EXIT_FAILURE);
    }
    pause();

    //ukoncenie procesov P1 a P2
    int state;
    waitpid(pidpr, &state, WUNTRACED);
    kill(pidP1,SIGUSR2);
    kill(pidP2,SIGUSR2);

    //vytvaranie semaforu S1
    int sem1;
    printf("vytvaram semafor S1\n");
    sem1 = semget(IPC_PRIVATE, 2, 0666 | IPC_CREAT);
    if (sem1 == -1) {
        perror("Nepodarilo sa vytvorit semafor S1");
        exit(EXIT_FAILURE);
    }
    arg.val = 0;
    semctl(sem1, 0, SETVAL, arg);
    arg.val = 0;
    semctl(sem1, 1, SETVAL, arg);


    //vytvaranie zdielanej pamate SM1
    int shm1;
    printf("vytvaram zdielanu pamat SM1\n");
    shm1 = shmget(IPC_PRIVATE, 1200, 0666 | IPC_CREAT);
    if (shm1 == -1) {
        perror("shmget");
        return 1;
    }

    char pipereadR2[10];
    memset(pipereadR2,0,10);
    sprintf(pipereadR2, "%d", pipeR2[0]);

    char semaphoreS1[10];
    memset(semaphoreS1,0,10);
    sprintf(semaphoreS1, "%d", sem1);

    char shmemSM1[12];
    memset(shmemSM1,0,12);
    sprintf(shmemSM1, "%d", shm1);

    //vytvaranie semaforu S2
    int sem2;
    printf("vytvaram semafor S2\n");
    sem2 = semget(IPC_PRIVATE, 2, 0666 | IPC_CREAT);
    if (sem2 == -1) {
        perror("Nepodarilo sa vytvorit semafor S2");
        exit(EXIT_FAILURE);
    }

    //nastavenie semaforu
    arg.val = 0;
    semctl(sem2, 0, SETVAL, arg);
    arg.val = 0;
    semctl(sem2, 1, SETVAL, arg);


    //vytvaranie zdielanej pamate SM2
    int shm2;
    printf("vytvaram zdielanu pamat SM2\n");
    shm2 = shmget(IPC_PRIVATE, 1200, 0666 | IPC_CREAT);
    if (shm2 == -1) {
        perror("shmget");
        return 1;
    }


    char semaphoreS2[10];
    memset(semaphoreS2,0,10);
    sprintf(semaphoreS2, "%d", sem2);

    char shmemSM2[12];
    memset(shmemSM2,0,12);
    sprintf(shmemSM2, "%d", shm2);


    //vytvorenie a spustenie procesu Serv2

    printf("vytvaram proces Serv2\n");
    pidServ2=fork();
    if(pidServ2==0){
        printf("Fork Serv2 vytvoreny\n");
        if(execl("proc_serv2","proc_serv2",argv[2],(char*)NULL)<0){
            perror("Nepodarilo sa spustit proces Serv2\n");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    if(pidServ2<0){
        perror("Fork pre Serv2 sa nepodaril\n");
        exit(EXIT_FAILURE);
    }
    pause();

    
    //vytvorenie a spustenie procesu Serv1

    printf("vytvaram proces Serv1\n");
    pidServ1=fork();
    if(pidServ1==0){
        printf("Fork Serv1 vytvoreny\n");
        if(execl("proc_serv1","proc_serv1",argv[1],argv[2],(char*)NULL)<0){
            perror("Nepodarilo sa spustit proces Serv1\n");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    if(pidServ1<0){
        perror("Fork pre Serv1 sa nepodaril\n");
        exit(EXIT_FAILURE);
    }
    pause();

    //vytvorenie a spustenie procesu D
    printf("vytvaram proces D\n");
    pidD=fork();
    if(pidD==0){
        printf("Fork D vytvoreny\n");
        if(execl("proc_d","proc_d",semaphoreS2,shmemSM2,argv[1],(char*)NULL)<0){
            perror("Nepodarilo sa spustit proces D\n");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    if(pidD<0){
        perror("Fork pre D sa nepodaril\n");
        exit(EXIT_FAILURE);
    }
    pause();

    //vytvorenie a spustenie procesu T
    printf("vytvaram proces T\n");
    pidT=fork();
    if(pidT==0){
        printf("Fork T vytvoreny\n");
        if(execl("proc_t","proc_t",pipereadR2,semaphoreS1,shmemSM1,(char*)NULL)<0){
            perror("Nepodarilo sa spustit proces T\n");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    if(pidT<0){
        perror("Fork pre T sa nepodaril\n");
        exit(EXIT_FAILURE);
    }
    pause();


    //vytvoranie a spustenie procesu S
    printf("vytvaram proces S\n");
    pidS=fork();
    if(pidS==0){
        printf("Fork S vytvoreny\n");
        if(execl("proc_s","proc_s",shmemSM1,semaphoreS1,shmemSM2,semaphoreS2,(char*)NULL)<0){
            perror("Nepodarilo sa spustit proces S\n");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    if(pidS<0){
        perror("Fork pre S sa nepodaril\n");
        exit(EXIT_FAILURE);
    }
    pause();

    pause();
  

    return 0;
 }