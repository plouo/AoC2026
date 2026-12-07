#ifndef __VECTOR__
#define __VECTOR__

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


typedef struct ptrVector{
  void** data;
  int size;
  int capacity;
}ptrvector;

intvector createiv();

void resizeiv(intvector* v, int N);

void pushiv(intvector* v, int x);

charvector createcv();

void resizecv(charvector* v, int N);

void pushcv(charvector* v, char x);

stringvector createsv();
void resizesv(stringvector* v, int N);

void pushsv(stringvector* v, char* x);

//ptrvector createpv();
//
//void resizepv(ptrvector* v, int N);
//
//void pushpv(ptrvector* v, void* x);

void affichetab(int* tab,int taille);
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
#endif