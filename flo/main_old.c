#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include "vector.h"
#include "list.h"
#include "fichiers.h"



typedef struct pt
{
    uint64_t id;
    int x;
    int y;
}Pt;

uint64_t to_num(char* ch);

int extract_str_to_char(char* ch,char c);

int find(uint64_t id,Pt* tab, int t_size);

Pt find_rec(stringvector sv, uint64_t id,Pt* tab, int* t_size,Pt* tab2, int* t_size2);


int main(void)
{
    stringvector sv = createsv();
    extract_lines2("input.txt",&sv);

    uint64_t pelle = to_num("X");

    int ipelle = 0;
    for(int i = 0; i < sv.size; i++)
    {
        int a= extract_str_to_char(sv.data[i],' ');
        sv.data[i][a] = '\0';
        if(strcmp("SHOVEL",sv.data[i])==0)
        {
            ipelle = i;
        }

        sv.data[i][a] = ' ';
    }
    Pt tab [1000] = {{0,0,0}};
    int size = 0;
    printf("%llu,%llu\n",to_num("FBSFFD"),pelle);
    Pt p = find_rec(sv,pelle,tab,&size);

    printf("%d,%d\n",p.x,p.y);




    return 0;
}


uint64_t to_num(char* ch)
{
    uint64_t l = 0; 
    for(int i =0; ch[i] != '\0';i++)
    {
        uint64_t lt = ch[i];
        l = (l << 8) | lt;
    }
    return l;
}

int extract_str_to_char(char* ch,char c)
{
    int i = 0;
    while(ch[i] != '\0' && ch[i] != c){i++;}
    return i;
}

void ligne_formatage()


Pt find_rec(stringvector sv, uint64_t id,Pt* tab, int* t_size,Pt* tab2, int* t_size2)
{
    printf("%llu\n",id);
    int i = 0;
    while(i < sv.size)
    {
        int a = extract_str_to_char(sv.data[i],' ');
        sv.data[i][a] = '\0';
        if(id == to_num(sv.data[i]))
        {
            sv.data[i][a] = ' ';
            break;
        }
        sv.data[i][a] = ' ';
        i++;
    }
    if(i == sv.size)
    {

    }
    char* str = sv.data[i];
    printf("%s\n",str);
    int s1 = extract_str_to_char(str,' ');

    char ic = str[s1+4];
    if(ic == 'a')
    {
        printf("(a)\n");
        int in1 = extract_str_to_char(str+s1+7,',');
        str[s1+7+in1] = '\0';
        int n1 = atoi(str+s1+7);
        str[s1+7+in1] = ',';
        int n2 = atoi(str+s1+in1+8);

        tab[*t_size].id = id;
        tab[*t_size].x = n1;
        tab[*t_size].y = n2;
        *t_size += 1;
        return tab[(*t_size)-1];
    }
    else if(ic == '+' || ic == '-')
    {
        printf("(+/-)\n");
        int in1 = extract_str_to_char(str+s1+4,',');
        str[s1+4+in1] = '\0';
        int n1 = atoi(str+4+s1);
        //printf("%d\n",n1);
        str[s1+4+in1] = ',';
        int in2 = extract_str_to_char(str+s1+in1+5,' ');
        str[s1+in1+5+in2] = '\0';
        int n2 = atoi(str+s1+in1+5);
        //printf("%d\n",n2);
        str[s1+in1+5+in2] = ' ';
        //printf("%s\n",str+s1+in1+in2+5);

        //printf("%s\n",str+s1+in1+in2+11);
        uint64_t p2 = to_num(str+s1+in1+in2+11);
        int i = find(p2,tab,*t_size);
        Pt pnt;
        if(i == -1)
        {
            pnt = find_rec(sv,p2,tab,t_size);
        }
        else
        {
            pnt = tab[i];
        }
        printf("%d,%d\n",pnt.x,pnt.y);
        pnt.x += n1;
        pnt.y += n2;
        printf("%d,%d\n",pnt.x,pnt.y);
        return pnt;
    }
    else if(ic == 'b')
    {
        printf("(b)\n");
        int in1 = extract_str_to_char(str+s1+12,' ');
        str[s1+12+in1] = '\0';
        uint64_t id1 = to_num(str+s1+12);
        str[s1+12+in1] = ' ';
        //printf("%s\n",str+s1+in1+5);
        uint64_t id2 = to_num(str+s1+in1+17);
        //printf("%s\n",str+s1+in1+17);
        
        int i1 = find(id1,tab,*t_size);
        Pt pnt1;
        if(i1 == -1)
        {
            pnt1 = find_rec(sv,id1,tab,t_size);
        }
        else
        {
            pnt1 = tab[i1];
        }
        int i2 = find(id2,tab,*t_size);
        Pt pnt2;
        if(i2 == -1)
        {
            pnt2 = find_rec(sv,id2,tab,t_size);
        }
        else
        {
            pnt2 = tab[i2];
        }

        Pt pt = {id,(pnt1.x+pnt2.x)/2,(pnt1.y+pnt2.y)/2};
        //printf("%d,%d\n",pt.x,pt.y);
        return pt;

    }
    else
    {
        printf("erreur quelque part");
    }
}

int find(uint64_t id,Pt* tab, int t_size)
{
    for(int i = 0; i< t_size; i++)
    {
        if(id == tab[i].id)
            return i;
    }
    return -1;
}
