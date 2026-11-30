#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct intVector{
  int* data;
  int size;
  int capacity;
} intvector;

typedef struct charVector{
  char* data;
  int size;
  int capacity;
} charvector;

typedef struct stringVector{
  char** data;
  int size;
  int capacity;
} stringvector;

intvector createiv(){
  intvector v;
  v.data=NULL;
  v.size=0;
  v.capacity=0;
  return v;
}

void resizeiv(intvector* v, int N){
  int* data = (int*)malloc(sizeof(int)*N);
  if(data==NULL){fprintf(stderr,"erreur allocation de data"); exit(1);}
  for(int i=0; i<v->size; i++){
    data[i]=v->data[i];
  }
  if(v->data!=NULL) free(v->data);
  v->data=data;
  v->capacity=N;
}

void pushiv(intvector* v, int x){
  if(v->size>=v->capacity){
    if(v->capacity==0) resizeiv(v,1);
    else resizeiv(v,(v->capacity)*2);
  }
  v->data[v->size]=x;
  v->size++;
}

charvector createcv(){
  charvector v;
  v.data=NULL;
  v.size=0;
  v.capacity=0;
  return v;
}

void resizecv(charvector* v, int N){
  char* data = (char*)malloc(sizeof(char)*N);
  if(data==NULL){fprintf(stderr,"erreur allocation de data"); exit(1);}
  for(int i=0; i<v->size; i++){
    data[i]=v->data[i];
  }
  if(v->data!=NULL) free(v->data);
  v->data=data;
  v->capacity=N;
}

void pushcv(charvector* v, char x){
  if(v->size>=v->capacity){
    if(v->capacity==0) resizecv(v,1);
    else resizecv(v,(v->capacity)*2);
  }
  v->data[v->size]=x;
  v->size++;
}

stringvector createsv(){
  stringvector v;
  v.data=NULL;
  v.size=0;
  v.capacity=0;
  return v;
}

void resizesv(stringvector* v, int N){
  char** data = (char**)malloc(sizeof(char*)*N);
  if(data==NULL){fprintf(stderr,"erreur allocation de data"); exit(1);}
  for(int i=0; i<v->size; i++){
    data[i]=v->data[i];
  }
  if(v->data!=NULL) free(v->data);
  v->data=data;
  v->capacity=N;
}

void pushsv(stringvector* v, char* x){
  if(v->size>=v->capacity){
    if(v->capacity==0) resizesv(v,1);
    else resizesv(v,(v->capacity)*2);
  }
  v->data[v->size]=x;
  v->size++;
}

/*int main(void){
  stringvector v = createsv();
  pushsv(&v, "ligne 1");
  pushsv(&v, "ligne 2");
  pushsv(&v, "ligne 3");
  pushsv(&v, "ligne 4");
  pushsv(&v, "finfin");
  printf(v.data[2]);
  return 0;
}*/
