#ifndef BUFF_H
#define BUFF_H

typedef struct {
    int in;
    int out;
    int size;
    int produced_count;
    int consumed_count;
    int total;
    int buffer[];
}Shared;

int buffer_insert(Shared *sb,int item);
int buffer_remove(Shared *sb,int *item);
#endif