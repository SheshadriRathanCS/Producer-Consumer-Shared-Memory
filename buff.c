#include "buff.h"

int buffer_insert(Shared *sb,int item){
    int next=(sb->in +1)%sb->size;
    if(next==sb->out) return -1;
    sb->buffer[sb->in]=item;
    sb->in=next;
    sb->produced_count++;
    return 0;
}

int buffer_remove(Shared *sb,int *item){
    if(sb->in==sb->out)return -1;
    *item = sb->buffer[sb->out];
    sb->out=(sb->out+1)% sb->size;
    sb->consumed_count++;
    return 0;
}