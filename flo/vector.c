#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "vector.h"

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


void affichetab(int* tab,int taille){
  //affiche le tableau x1,x2,...,xn,
  for(int i=0; i<taille; i++){
    printf("%d,",tab[i]);
  }
  printf("\n");
}

/*
ptrvector createpv(){
  ptrvector v;
  v.data=NULL;
  v.size=0;
  v.capacity=0;
  return v;
}

void resizepv(ptrvector* v, int N){
  void** data = malloc(sizeof(void*)*N);
  if(data==NULL){fprintf(stderr,"erreur allocation de data"); exit(1);}
  for(int i=0; i<v->size; i++){
    data[i]=v->data[i];
  }
  if(v->data!=NULL) free(v->data);
  v->data=data;
  v->capacity=N;
}

void pushpv(ptrvector* v, void* x){
  if(v->size>=v->capacity){
    if(v->capacity==0) resizepv(v,1);
    else resizepv(v,(v->capacity)*2);
  }
  v->data[v->size]=x;
  v->size++;
}
*/