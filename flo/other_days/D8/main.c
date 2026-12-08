#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include "vector.h"

void pos_rec(uint64_t sz,uint64_t i,uint64_t* pos, int nb_pos, uint64_t objectif);

int main(void)
{
    /*
    char* seed = "rbpvndfg";
    charvector sd = createcv();
    int length  = 16;
    int start = 1626;
    for(int i = 0; i< 8; i++)
    {
        pushcv(&sd,seed[i]);
        printf("%c",sd.data[i]);
    }
    printf("\n");
    int s = 1;
    while(sd.size < start+length)
    {
        for(int i = 0; i< sd.size; i++)
        {
            printf("%c",sd.data[i]);
        }
        printf("\n");
        for(int i = 2*(s-1); i>=(s-1);i--)
        {
            pushcv(&sd,sd.data[i]);
            
        }
        s++;
    }
    for(int i = 0; i< sd.size; i++)
    {
        printf("%c",sd.data[i]);
    }
    pushcv(&sd,'\0');
    printf("%s\n",sd.data);
    for(int i = start-1; i <start+length-1;i++)
    {
        putchar(sd.data[i]);
    }
    putchar('\n');*/

    uint64_t sz = 8;
    char* seed = "rbpvndfg";
    uint64_t objectif = 100000000000000 + 1626+16+1;
    uint64_t i = 1;
    uint64_t pos[16];
    int nb_pos = 16;
    for(int i = 0; i< nb_pos;i++)
    {
        pos[i] = 100000000000000 + 1625 + i;
        printf("%llu\n",pos[i]);
    }
    printf("\n\n");
    while(sz < objectif)
    {
        sz = i+sz;
        i++;
    }
    while(i>0)
    {
        for(int j = 0; j<nb_pos; j++)
        {
            if(pos[j] >= sz-i+1)
            {
                printf("(c) index : %llu -> %llu\n",pos[j],sz - pos[j] + i -2);
                pos[j] = sz - pos[j] + i -3;
            }
        }
        i --;
        sz -= i;
    }
    //pos_rec(sz,1,pos,8,objectif);
    for(int i = 0; i< nb_pos;i++)
    {
        printf("%c",seed[pos[i]]);
    }


    
}

void pos_rec(uint64_t sz,uint64_t i,uint64_t* pos, int nb_pos, uint64_t objectif)
{
    printf("call : i:%llu sz:%llu\n",i,sz);
    if(sz<objectif)
    {
        pos_rec(i+sz,i+1,pos,nb_pos,objectif);
    }
    printf("depile : i:%llu sz:%llu\n",i,sz);
    for(int j = 0; j<nb_pos; j++)
    {
        if(pos[j] >= sz-i+1)
        {
            printf("(c) index : %llu -> %llu\n",pos[j],sz - pos[j] + i -2);
            pos[j] = sz - pos[j] + i -3;
        }
    }
    return;
}