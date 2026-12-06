#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fichiers.h"
#include "vector.h"
#include "list.h"
#include "tree.h"

#define MAP_SIZE 10000
#define NB_INSTR 9

int call(char* c, int input);

int num(int n,int input);
int star(int n,int input);
int divi(int n,int input);
int arrow(int n1,int n2,int input);
int oct(int input); 
int bksp(int input);

int nxt_perm(int tab[], int mod_tab[],int n);

//void to_str(char* str, int num);
int puis(int a, int n);

void eval(Tree* tr,int* map,char** instr);

void eval2(int val,int * map,char** instr);

int divi_euclidienne(int a, int b);

int main(void)
{
    /*stringvector sv = createsv();
    extract_lines_sep("input.txt",&sv,' ');
    for(int i = 0; i < sv.size; i++)
    {
        //printf("%s\n",sv.data[i]);
    }*/
    //char* tab1[] = {"[0->3]","[9]","[4]"};
    //char* tab[] = {"[9]", "[*9]", "[/2]", "[1->9]", "[oct]", "[bksp]"};
    char* tab[] = {"[0->3]", "[/2]", "[9]", "[bksp]", "[oct]", "[*5]", "[1->9]", "[4]", "[*7]"};
    //char* tab3[] = {"[0->3]", "[/2]", "[9]", "[bksp]", "[oct]", "[*5]", "[1->9]", "[4]", "[*7]","[]"};
    Tree* tr = create_node(0);
    int map[MAP_SIZE] = {0};
    map[0] = 1;
    //printf("%d\n",divi_euclidienne(21,2));
    eval(tr,map,tab);
    //printf("%d\n",call("[oct]",9999));


    int s = 0;
    for(int i = 0; i<MAP_SIZE; i++)
    {
        if(map[i] != 0)
            s+=i;
    }
    printf("%d",s);

    free_tree(tr);
    return 0;
}

int nxt_perm(int tab[], int mod_tab[],int n)
{
    for(int i = n-1; i>=0; i--)
    {
        tab[i] = (tab[i]+1)%mod_tab[i]; 
        if(tab[i] != 0)
            return 0;
    }
    return -1;
}



int call(char* c, int input)
{
    if(c[1] == ']')
        return input;
    if(c[1] == '*')
    {
        return star(c[2]-'0',input);
    }
    if(c[1] == '/')
    {
        return divi(c[2]-'0',input);
    }
    if(c[1] == 'o')
    {
        return oct(input);
    }
    if(c[1] == 'b')
    {
        return bksp(input);
    }
    if(c[2] == '-')
    {
        int n1 = c[1]-'0';
        int n2 = c[4]-'0';
        return arrow(n1,n2,input);
    }
    return num(c[1]-'0',input);
}

int num(int n,int input)
{
    //printf("(n) ");
    return input*10 +n;
}
int star(int n,int input)
{
    //printf("(s) ");
    return input*n;
}
int divi(int n,int input)
{
    //printf("(d) ");
    return input/n;
}
int arrow(int n1,int n2,int input)
{
    //printf("(a) ");
    if(input == 0)
        return n2;
    
    char s[5] = {'\0'};
    itoa(input,s,10);
    char c1 = n1 + '0';
    char c2 = n2 + '0';
    for(int i = 0; i< strlen(s); i++)
    {
        if(s[i] == c1)
            s[i] = c2;
    }
    return atoi(s);
}

/*
void to_str(char* str, int num)
{
    for(int i = 2; i>=0; i--)
    {
        int c = num - ((num/10)*10);
        str[i] = c+'0';
        num = num/10;
    }
}*/

int oct(int input)
{
    //printf("(o) ");
    char so[9] = {'\0'};
    for(int i = 7; i>=0; i--)
    {
        int b = puis(8,i);
        int q = input/b;
        int r = input % b;
        input = r;
        so[7-i] = q+'0';
    }
    return atoi(so);
}
int bksp(int input)
{
    //printf("(b) ");
    return input / 10;
}

int puis(int a, int n)
{
    int r = 1;
    for(int i =0; i< n; i++)
    {
        r*= a;
    }
    return r;
}

void eval2(int val,int * map,char** instr)
{
    //printf("a\n");
    int tab[NB_INSTR] = {0};
    int tb_sz = 0;
    for(int i = 0; i< NB_INSTR; i++)
    {
        int out = call(instr[i],val);
        if(out < 10000 && map[out] == 0)
        {
            printf("%d\n",out);
            map[out] = 1;
            tab[tb_sz] = out;
            tb_sz++;
        }
    }
    for(int i = 0; i< tb_sz;i++)
    {
        eval2(tab[i],map,instr);
    }

}

void eval(Tree* tr,int* map,char** instr)
{
    int tab[NB_INSTR] = {0};
    int tb_sz = 0;
    for(int i = 0; i< NB_INSTR; i++)
    {
        int out = call(instr[i],tr->val);
        if(out < 10000 && map[out] == 0)
        {
            printf("%d\n",out);
            map[out] = 1;
            tab[tb_sz] = out;
            tb_sz++;
        }
    }
    if(tb_sz == 0)
        return;
    
    tab_to_nodes(tab,tb_sz,tr);
    for(int i = 0; i< tb_sz;i++)
    {
        eval(tr->nodes[i],map,instr);
    }

}

int divi_euclidienne(int a, int b)
{
    int q = 0;
    while(a>=0)
    {
        a-=b;
        q++;
    }
    return q-1;
}