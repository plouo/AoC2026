#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include "vector.h"
#include "str.h"
#include "fichiers.h"


typedef struct Vecteur
{
  int x;
  int y;
}vecteur;

typedef struct Cell
{
  char* s;
  vecteur v;
}cell;

typedef struct{
  char info;
  char* A;
  char* B;
  char* C;
  int x;
  int y;
} instruct;

typedef struct persoVector{
  instruct* data;
  int size;
  int capacity;
} persovector;

persovector createpv(){
  persovector v;
  v.data=NULL;
  v.size=0;
  v.capacity=0;
  return v;
}

void resizepv(persovector* v, int N){
  instruct* data = (instruct*)malloc(sizeof(instruct)*N);
  if(data==NULL){fprintf(stderr,"erreur allocation de data"); exit(1);}
  for(int i=0; i<v->size; i++){
    data[i]=v->data[i];
  }
  if(v->data!=NULL) free(v->data);
  v->data=data;
  v->capacity=N;
}

void pushpv(persovector* v, instruct x){
  if(v->size>=v->capacity){
    if(v->capacity==0) resizepv(v,1);
    else resizepv(v,(v->capacity)*2);
  }
  v->data[v->size]=x;
  v->size++;
}

vecteur vectFind(instruct* tab, int N, char* point){
  vecteur res;
  res.x=0;
  res.y=0;
  int i=0;
  for(; i<N&&!(tab[i].info=='a'&&strcmp(tab[i].A,point)==0); i++);
  if(i<N){
    res.x=tab[i].x;
    res.y=tab[i].y;
  }
  return res;
}

int find(char* id,cell* tab, int t_size)
{
    for(int i = 0; i< t_size; i++)
    {
        if(strcmp(id,tab[i].s) == 0)
            return i;
    }
    return -1;
}


vecteur eval(persovector pv, instruct ins,cell* tab, int* t_size,char** tab_e,int* te_size);
vecteur find_rec(persovector pv, char* id,cell* tab_c, int* tc_size,char** tab_e,int* te_size);
  //début du main

int main(void){
  stringvector v = createsv();
  extract_lines2("input.txt",&v);
  for(int i=0; i<v.size; i++) {
    printf(v.data[i]);
    printf("\n");
  }
  printf("-----------------------\n");

  persovector tabV=createpv();
  resizepv(&tabV,v.size);
  tabV.size=v.size;
  instruct* tab=tabV.data;

  for(int i=0; i<v.size; i++){
    char* string=v.data[i];
    int len=strlen(string);
    stringvector phrase=createsv();
    charvector word=createcv();
    int j=0;
    while(j<len){
      while(!charin(" ,",string[j])){
        pushcv(&word,string[j]);
        j++;
      }
      pushcv(&word, '\0');
      printf("%s",word.data);
      printf(" ");
      pushsv(&phrase, word.data);
      word=createcv();
      j++;
    }
    printf("\n");
    instruct current;
    current.info='0';
    current.A="0x0";
    current.B="0x0";
    current.C="0x0";
    current.x=0;
    current.y=0;
    for(j=0; j<phrase.size; j++){
      char* currentword=phrase.data[j];
      if(j>0){
        char* lastword=phrase.data[j-1];
        if(strcmp(lastword,"at")==0){
          current.info='a';
          current.x=stoint(currentword);
        } else if(strcmp(lastword,"is")==0&&strcmp(currentword,"at")!=0&&strcmp(currentword,"between")!=0){
          current.info='f';
          current.x=stoint(currentword);
        } else if(strcmp(lastword,"between")==0) {
          printf("actual: %s last: %s\n",currentword,lastword);
          current.info='b';
          current.B=currentword;
        } else if(strcmp(lastword,"and")==0) {
          current.C=currentword;
        } else if(strcmp(lastword,"from")==0) {
          current.B=currentword; 
        }else if(isint(lastword)&&isint(currentword)){
          current.y=stoint(currentword);
        }
      } else {
        current.A=currentword;
      }
    }
    printf("info:%c A:%s B:%s C:%s x:%d y:%d\n",current.info,current.A,current.B,current.C,current.x,current.y);
    printf("----------------\n");
    tab[i]=current;
  }
  cell tabc[1000] = {NULL,{0,0}};
  int t_size = 0;
  char* tab_e[1000] = {NULL};
  int te_size = 0;
  vecteur vect = find_rec(tabV,"KN",tabc,&t_size,tab_e,&te_size);
  printf("%d,%d\n",vect.x,vect.y);

}





vecteur eval(persovector pv, instruct ins,cell* tab, int* t_size,char** tab_e,int* te_size)
{
  if(ins.info == 'a')
  {
    tab[*t_size].s = ins.A;
    tab[*t_size].v.x = ins.x;
    tab[*t_size].v.y = ins.y;
    *t_size += 1;
    return tab[(*t_size)-1].v;
  }
  if(ins.info == 'f')
  {
    int i = find(ins.B,tab,*t_size);
    vecteur v;
    if(i == -1)
    {
      v = find_rec(pv,ins.B,tab,t_size,tab_e,te_size);
    }
    else
    {
      v = tab[i].v;
    }
    v.x += ins.x;
    v.y += ins.y;
    return v;
  }
  if(ins.info == 'b')
  {
    int i1 = find(ins.B,tab,*t_size);
    vecteur v1;
    if(i1 == -1)
    {
      v1 = find_rec(pv,ins.B,tab,t_size,tab_e,te_size);
    }
    else
    {
      v1 = tab[i1].v;
    }
    int i2 = find(ins.C,tab,*t_size);
    vecteur v2;
    if(i2 == -1)
    {
      v2 = find_rec(pv,ins.C,tab,t_size,tab_e,te_size);
    }
    else
    {
      v2 = tab[i2].v;
    }

    vecteur v = {(v1.x+v2.x)/2,(v1.y+v2.y)/2};
    return v;
  }
}

vecteur find_rec(persovector pv, char* id,cell* tab_c, int* tc_size,char** tab_e,int* te_size)
{
  tab_e[*te_size] = id;
  int i = 0;
  while(i < pv.size && strcmp(id,pv.data[i].A) != 0){i++;}
  if(i<pv.size)
  {
    instruct ins = pv.data[i];
    return eval(pv,ins,tab_c,tc_size,tab_e,te_size);
  }

}
