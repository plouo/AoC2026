#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "vector.h"
#include "fichiers.h"
#include "str.h"

void mulmat(int* tab,int N, int coeff){
  for(int i=0; i<N; i++){
    tab[i]*=coeff;
  }
}

typedef int** matrix;

void add(int* l1, int* l2,int cl1, int cl2, int l)
{
    for(int i = 0; i<l; i++)
    {
        l2[i] = (cl1* l1[i]) + (cl2 * l2[i]);
    }
}

void swap_val(int* tab, int i, int j)
{
    int temp = tab[i];
    tab[i] = tab[j];
    tab[j] = temp;
}


void swap_line(int** tab, int i, int j)
{
    int* temp = tab[i];
    tab[i] = tab[j];
    tab[j] = temp;
}

bool meme_signe(int a, int b)
{
    return a*b > 0;
}

void decale(matrix m, int i,int h, int l)
{
    i++;
    for(;i<l;i++)
    {
        for(int j = 0; j < h; j++)
        {
            int temp = m[j][i-1];
            m[j][i-1] = m[j][i];
            m[j][i] = temp; 
        }
    }
}

void pivot_gauss(matrix m,int* tab, int h, int l)
{
    int c= 0;
    for(int i = 0; i< h; i++)
    {
        //printf("start:i,%d,l:%d,h:%d",i,l,h);
        int j = 0;
        bool nul = true;
        while(j<i){
            //printf("\ti:%d,j:%d",i,j);
            if(m[j][i] != 0)
                nul = false;
            //printf("...\n");
            j++;
        }
        //printf("... \n");
        while(j<h && m[j][i]==0){j++;}
        if(j == h && nul)
        {
            printf("nul\t");
            decale(m,i,h,l);
            printf("[]\n");
            i--;
            c++;
        }
        if(j == h)
            continue;
        int p = j;
        //printf("p:%d\n",p);
        j=i;
        //printf("pas nul\t");
        while(j<h)
        {
            if(p == j)
            {
                j++;
                continue;
            }
            if(m[j][i] != 0)
            {
                int cl1 = - m[j][i];
                int cl2 = m[p][i];
                
                add(m[p],m[j],cl1,cl2,l);
                tab[j] = cl1* tab[p] + cl2 * tab[j];
            }
            j++;
        }
        swap_line(m,i,p);
        swap_val(tab,i,p);
        //printf("[]\n");
    }
}



//info est soit a soit f soit b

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

int substitRec(int** matrice, int H, int L, int* seconds, int diagI){
  int res=seconds[diagI];
  for(int j=diagI+1; j<L; j++){
    if(matrice[diagI][j]!=0){
      res+=matrice[diagI][j]*substitRec(matrice,H,L,seconds,j);
    }
  }
  return res;
}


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

  stringvector points=createsv();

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
          if(!sinsv(points,currentword)) pushsv(&points,currentword);
        } else if(strcmp(lastword,"and")==0) {
          current.C=currentword;
          if(!sinsv(points,currentword)) pushsv(&points,currentword);
        } else if(strcmp(lastword,"from")==0) {
          current.B=currentword; 
          if(!sinsv(points,currentword)) pushsv(&points,currentword);
        }else if(isint(lastword)&&isint(currentword)){
          current.y=stoint(currentword);
        }
      } else {
        current.A=currentword;
        if(!sinsv(points,currentword)) pushsv(&points,currentword);
      }
    }
    printf("info:%c A:%s B:%s C:%s x:%d y:%d\n",current.info,current.A,current.B,current.C,current.x,current.y);
    printf("----------------\n");
    tab[i]=current;
  }

  printf("taille v:%d taille tabV:%d\n",v.size,tabV.size);


  int H=v.size;
  int L=points.size;

  printf("H:%d L:%d\n",H,L);

  int* secondsx = (int*)malloc(sizeof(int)*H);
  int* secondsy = (int*)malloc(sizeof(int)*H);

  int** matricex = (int**)malloc(sizeof(int*)*H);
  int** matricey = (int**)malloc(sizeof(int*)*H);
  for(int i=0; i<H; i++){
    int* lignex = (int*)malloc(sizeof(int)*L);
    int* ligney = (int*)malloc(sizeof(int)*L);
    if(tab[i].info=='f'||tab[i].info=='a'){
      secondsx[i]=tab[i].x;
      secondsy[i]=tab[i].y;
    } else {
      secondsx[i]=0;
      secondsy[i]=0;
    }
    for(int j=0; j<L; j++){
      lignex[j]=0;
      ligney[j]=0;
      if(tab[i].info=='a'){
        if(strcmp(points.data[j],tab[i].A)==0){
          lignex[j]=1;
          ligney[j]=1;
        }
      } else if(tab[i].info=='f'){
        if(strcmp(points.data[j],tab[i].A)==0){
          lignex[j]=1;
          ligney[j]=1;
        } else if(strcmp(points.data[j],tab[i].B)==0){
          lignex[j]=-1;
          ligney[j]=-1;  
        }
      } else if(tab[i].info=='b'){
        if(strcmp(points.data[j],tab[i].A)==0){
          lignex[j]=2;
          ligney[j]=2;
        } else if(strcmp(points.data[j],tab[i].B)==0||strcmp(points.data[j],tab[i].C)==0){
          lignex[j]=-1;
          ligney[j]=-1;  
        }
      }
    }
    matricex[i]=lignex;
    matricey[i]=ligney;
  }
/*
  int matrice[3][4]={
    {0,0,2,1},
    {0,1,2,-1},
    {0,1,2,-3}
  };

  int seconds[3]={1,2,0};

  int H=3;
  int L=4;

  int* secondsx = (int*)malloc(sizeof(int)*H);
  int* secondsy = (int*)malloc(sizeof(int)*H);

  int** matricex = (int**)malloc(sizeof(int*)*H);
  int** matricey = (int**)malloc(sizeof(int*)*H);
  for(int i=0; i<H; i++){
    int* lignex = (int*)malloc(sizeof(int)*L);
    int* ligney = (int*)malloc(sizeof(int)*L);
    secondsx[i]=seconds[i];
    secondsy[i]=seconds[i];
    for(int j=0; j<L; j++){
      lignex[j]=matrice[i][j];
      ligney[j]=matrice[i][j];
      }
    matricex[i]=lignex;
    matricey[i]=ligney;
  }*/

  //ECHELONNAGE, PIVOT DE GAUSS

  printf("oncommenceflo\n");

  pivot_gauss(matricex,secondsx,H,L);
  pivot_gauss(matricey,secondsy,H,L);
  
  //RECHERCHE
  /*
  for(int j=0; j<H; j++){
    for(int i=0; i<L; i++){
        if(i>=H)
        printf("#");
      printf("%d,",matricex[j][i]);
    }
    printf("%d",secondsx[j]);
    printf("\n\n");
  }*/

  printf("fin de tab\n");
  /*printf("Fin de boucle\n");
  int iX=0;
  for(;iX<L&&(strcmp("X",points.data[iX])!=0);iX++);
  if(iX>=L) printf("erreur iX\n");*/
  int iX=0;
  /*int coordx=substitRec(matricex,H,L,secondsx,iX);
  int coordy=substitRec(matricey,H,L,secondsy,iX);*/

  for(int i=H-1; i>=iX; i--){
    for(int j=i+1; j<L; j++){
      int coeffi=matricex[j][j];
      int coeffj=matricex[i][j];
      mulmat(matricex[i],L,coeffi);
      secondsx[i]*=coeffi;
      matricex[i][j]=0;
      secondsx[i]-=coeffj*secondsx[j];
    }
  }

  printf("en x:%d en y:%d\n",secondsx[iX],secondsy[iX]);
  printf("coeff:%d\n",matricex[iX][iX]);

    /*for (int i = H-1; i>0; i--)
    {
        for(int j = i-1; j >= 0; j--)
        {
            int p =i;
            int cl1 = - matricex[j][i];
            int cl2 = matricex[p][i];
                
            add(matricex[p],matricex[j],cl1,cl2,H);
            secondsx[j] = cl1* secondsx[p] + cl2 * secondsx[j];
        }
    } 

  printf("%d coeff:%d\n",secondsx[0],matricex[0][0]);*/

  return 0;
}
