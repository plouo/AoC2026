#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "vector.h"
#include "fichiers.h"
#define MAP_SIZE 2500

typedef struct point
{
    bool def;
    int x;
    int y;
}Point;

typedef struct graph_node
{
    int n;
    int* tabi;
    Point* coords;
}Gnode;

void add_links(Gnode* map,char* line);
void nd_init(Gnode* map, int i);
bool lnk_to(Gnode* map, int v1, int v2);
void add_value(Gnode* map, int i, int v);

void coordinates(Gnode* map,int origin);
Point set_coords(int x, int y);
int inter(Gnode* map,int a, int b, int excl);


int main(void)
{
    stringvector sv = createsv();
    extract_lines2("input.txt",&sv);

    Gnode map[MAP_SIZE] = {{0,NULL,NULL}};
    
    for(int i = 0; i< sv.size; i++)
    {
        //printf("%s\n",sv.data[i]);
        add_links(map,sv.data[i]);
    }
    int j = 0;
    //printf("%d\n",j);
    while(j< MAP_SIZE && map[j].n != 2){j++;}

    coordinates(map,j);


    /*
    int prev = 0;
    for(int i = 0; i < 20; i++)
    {
        printf("%d, (%d,%d)\n",j,map[j].coords[0].x,map[j].coords[0].y);
        int k = 0;
        while(k < map[j].n && (map[map[j].tabi[k]].n >3 || map[j].tabi[k] == prev)){k++;}
        prev = j;
        j = map[j].tabi[k];
    }
    //printf("%d\n",j);
    int k = 0;
    while(k < map[j].n && (map[map[j].tabi[k]].n >3 || map[j].tabi[k] == prev)){k++;}
    int nxt = map[j].tabi[k];
    //printf("%d\n",nxt);

    int pprev = 0;
    int top = prev;
    int bot = nxt;
    for(int i = 0; i < 20; i++)
    {
        //printf("%d\n",j);
        int k = 0;
        while(k < map[j].n && (map[j].tabi[k] == top || map[j].tabi[k] == pprev || map[j].tabi[k] == bot)){k++;}
        pprev = j;
        j = map[j].tabi[k];
        top = inter(map,top,j,pprev);
        bot = inter(map,bot,j,pprev);
    }*/

    int k;
    for(int i = 0; i<MAP_SIZE; i++)
    {
        if(map[i].tabi != NULL && map[i].coords[0].x == 21 && map[i].coords[0].x == 21)
            k = i;
    }



    printf("milieu : %d\n",k);

    
    map[1].coords[0].y = 41- map[1].coords[0].y;
    map[2].coords[0].y = 41- map[2].coords[0].y;
    map[3].coords[0].y = 41- map[3].coords[0].y;
    map[2026].coords[0].y = 41- map[2026].coords[0].y;

    map[1].coords[1].x = 47;
    map[1].coords[1].y = 30;
    map[2].coords[1].x = 29;
    map[2].coords[1].y = 59;
    map[3].coords[1].x = 56;
    map[3].coords[1].y = 35;
    
    
    printf("x:%d, y:%d\ttx %d, ty: %d\n",map[1].coords[0].x,map[1].coords[0].y,map[1].coords[1].x-map[1].coords[0].x,map[1].coords[1].y-map[1].coords[0].y);
    printf("x:%d, y:%d\ttx %d, ty: %d\n",map[2].coords[0].x,map[2].coords[0].y,map[2].coords[1].x-map[2].coords[0].x,map[2].coords[1].y-map[2].coords[0].y);
    printf("x:%d, y:%d\ttx %d, ty: %d\n",map[3].coords[0].x,map[3].coords[0].y,map[3].coords[1].x-map[3].coords[0].x,map[3].coords[1].y-map[3].coords[0].y);
    printf("x:%d, y:%d\n",map[2026].coords[0].x,map[2026].coords[0].y);



    for(int i = 0; i<MAP_SIZE; i++)
    {
        if(map[i].tabi != NULL)
        {
            free(map[i].tabi);
            free(map[i].coords);
        }
    }
    return 0;
}

Point set_coords(int x, int y)
{
    Point p = {true,x,y};
    return p;
}

void swap(int* tab, int i, int j)
{
    int tmp = tab[i];
    tab[i] = tab[j];
    tab[j] = tmp;
}

void coordinates(Gnode* map,int origin)
{
    map[origin].coords[0] = set_coords(0,0);

    printf("%d\n",origin);
    
    //int right = map[origin].tabi[0];
    int bot = map[origin].tabi[1];

    //map[right].coords[0] = set_coords(1,0);
    map[bot].coords[0] = set_coords(0,1);
    
    int j = bot;
    int prev = origin;
    int y = 1;
    while(map[j].n > 2)
    {
        printf("%d, (%d,%d)\n",j,map[j].coords[0].x,map[j].coords[0].y);
        y++;
        int k = 0;
        while(k < map[j].n && (map[map[j].tabi[k]].n >3 || map[j].tabi[k] == prev)){k++;}
        prev = j;
        j = map[j].tabi[k];
        map[j].coords[0] = set_coords(0,y);
    }
    printf("%d, (%d,%d)\n",j,map[j].coords[0].x,map[j].coords[0].y);

    int i = origin;
    int lprev = 0;
    int x = 1;
    int k = 0;
    do
    {
        k = 0;
        while(k < map[i].n && (map[map[i].tabi[k]].n >3 || map[i].tabi[k] == lprev)){k++;}
        lprev = i;
        i = map[i].tabi[k];
        map[i].coords[0] = set_coords(x,0);

        int j = i;
        int prev = 0;
        int left = lprev;
        int y = 1;
        do
        {
            printf("%d, (%d,%d)\n",j,map[j].coords[0].x,map[j].coords[0].y);
            
            k = 0;
            while(k < map[left].n && map[map[left].tabi[k]].coords[0].y != y){k++;}
            j = inter(map,map[left].tabi[k],j,left);
            left = map[left].tabi[k];
            //printf("left : %d, y: %d\n",left,y);
            map[j].coords[0] = set_coords(x,y);
            y++;
        }while(map[j].n > 3 || (map[j].n > 2 && map[i].n == 2));
        x++;
    }while(map[i].n > 2);
}



int inter(Gnode* map,int a, int b, int excl)
{
    for(int i = 0; i < map[a].n;i++)
    {
        if(lnk_to(map,map[a].tabi[i],b) && map[a].tabi[i] != excl)
            return map[a].tabi[i];
    }
    return 0;
}

bool lnk_to(Gnode* map, int v1, int v2)
{
    //printf(" (c:%d) ", v1);
    for(int i = 0;i < map[v1].n;i++)
    {
        if(map[v1].tabi[i] == v2)
        {
            //printf(" (ct:%d) ", v1);
            return true;
        }
    }
    //printf(" (cf:%d) ", v1);
    return false;
}

void nd_init(Gnode* map, int i)
{
    map[i].n = 0;
    map[i].tabi = malloc(sizeof(int)* 4);
    if(map[i].tabi == NULL)
        printf("erreur allocation memoire\n");

    map[i].coords = malloc(sizeof(Point)* 12);
    if(map[i].coords == NULL)
        printf("erreur allocation memoire\n");
    for(int j = 0; j<12; j++)
    {
       map[i].coords[j].def = false;
       map[i].coords[j].x = 0;
       map[i].coords[j].y = 0;
    }
   
}

void add_value(Gnode* map, int i, int v)
{
    if(!lnk_to(map,i,v))
    {
        if(map[i].tabi == NULL)
            nd_init(map,i);
        map[i].tabi[map[i].n] = v;
        map[i].n++;
        //printf(" (a:%d) ", v);
    }
    //printf(" (at:%d) ", v);

}

void add_links(Gnode* map,char* line)
{
    char n1[5] = {'\0'};
    char*c = line;
    while(*c!='-')
    {
        n1[(int)(c-line)] = *c;
        c++;
    }

    int val = atoi(n1);
    //printf("%d-", val);
    if(map[val].tabi == NULL)
        nd_init(map,val);

    c++;
    char* c2 = c;
    char n[5] = {'\0'};
    while(*c!='\0')
    {
        if(*c == ',')
        {
            int v = atoi(n);
            //printf("%d,", v);
            add_value(map,val,v);
            add_value(map,v,val);
            for(int i = 0; i<5;i++){n[i] = '\0';}
            c++;
            c2 = c;
        }
        else
        {
            n[(int)(c-c2)] = *c;
            c++;
        }
    }
    int v = atoi(n);
    //printf("%d\n\n", v);
    add_value(map,val,v);
    add_value(map,v,val);
}