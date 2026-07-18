#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<time.h>
#include<sys/ipc.h>
#include<sys/shm.h>
#include<sys/sem.h>
#include<sys/wait.h>
#include "buff.h"

#define SEM_MUTEX 0
#define SEM_EMPTY 1
#define SEM_FULL 2

union semInt{
    int val;
    struct semid_ds *buff;
    unsigned short *array;
};
/*
 * Atomically decrement two semaphores.
 * Used to acquire multiple resources without race conditions.
 */
void P(int semid,int a,int b){
    struct sembuf ops[2]={{a,-1,0},{b,-1,0}};
    semop(semid,ops,2);
}

void V(int semid,int a,int b){
    struct sembuf ops[2]={{a,1,0},{b,1,0}};
    semop(semid,ops,2);
}
/*
 * Producer Process
 *
 * Waits until:
 *   1. An empty slot is available
 *   2. Mutex can be acquired
 *
 * Inserts an item into the shared circular buffer.
 */
void producer(int semid,Shared *sb,int id,int count){
    srand(getpid());
    for(int i=0;i<count;i++){
        // Wait for an empty slot and exclusive access
        P(semid,SEM_EMPTY,SEM_MUTEX);
        int item=id*1000+i;
        // Critical Section
        buffer_insert(sb,item);
        printf("Producer %d (pid=%d) produced %d\n",id,getpid(),item);
        // Release mutex and signal a full slot
        V(semid,SEM_MUTEX,SEM_FULL);
        usleep((rand()%300)*1000);
    }
    _exit(0);
}

void consumer(int semid,Shared *sb){
    srand(getpid());
    while(1){
        // if(sb->consumed_count>=sb->total){
        //     break;
        // }
        // Wait until buffer has data
    P(semid,SEM_FULL,SEM_MUTEX);
    int item;
    // Critical Section
    buffer_remove(sb,&item);
    printf("\tConsumer (pid=%d) consumed %d\n",getpid(),item);
    int done=(sb->consumed_count >= sb->total);
    // Release mutex and notify an empty slot
    V(semid,SEM_MUTEX,SEM_EMPTY);
    if(done)break;
    usleep((rand()%300)*1000);
    }
    _exit(0);
}

int main(int argc,char *argv[]){
    if(argc!=3){
        printf("Usage: %s <items_per_producer> <buffer_size>\n",argv[0]);
        return 1;
    }
    int items=atoi(argv[1]);
    int buffsize=atoi(argv[2]);
    size_t shm_size =sizeof(Shared)+buffsize*sizeof(int);
    int shmid=shmget(IPC_PRIVATE,shm_size,IPC_CREAT|0600);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }
    Shared *sb=shmat(shmid,NULL,0);
    if (sb == (void *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, NULL);
        exit(EXIT_FAILURE);
    }
    sb->in=sb->out=0;
    sb->size=buffsize;
    sb->produced_count=0;
    sb->consumed_count=0;
    sb->total=2*items;
    for(int i=0;i<buffsize;i++){
        sb->buffer[i]=-1;
    }
    int semid=semget(IPC_PRIVATE,3,IPC_CREAT|0600);
    if (semid == -1) {
        perror("semget");
        shmctl(shmid, IPC_RMID, NULL);
        exit(EXIT_FAILURE);
    }
    union semInt arg;
    unsigned short vals[3];
    vals[SEM_MUTEX]=1;
    vals[SEM_EMPTY]=buffsize-1;
    vals[SEM_FULL]=0;
    arg.array=vals;
    semctl(semid,0,SETALL,arg);
    printf("Buffer size =%d\n",buffsize);
    printf("Each producer generates %d items\n\n",items);
    if(fork()==0)producer(semid,sb,1,items);
    if(fork()==0)producer(semid,sb,2,items);

    if(fork()==0)consumer(semid,sb);
    while(wait(NULL)>0);
    printf("\nAll processes finished.Total consumed =%d\n",sb->consumed_count);
    shmdt(sb);
    shmctl(shmid,IPC_RMID,0);
    semctl(semid,0,IPC_RMID);
    return 0;
}

