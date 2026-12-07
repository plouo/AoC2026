#include "../headers.h"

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
  extract_lines("./input",&v);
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
  printf("nombre de points:%d\n",points.size);

  int H=v.size;
  int L=points.size;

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

  for(int i=0; i<H; i++){
    affichetab(matricex[i],L);
    printf("second membre:%d\n",secondsx[i]);
  }

  //ECHELONNAGE, PIVOT DE GAUSS

  

  //RECHERCHE

  int iX=0;
  for(;iX<L&&(strcmp("X",points.data[iX])!=0);iX++);
  if(iX>=L) printf("erreur iX\n");
  int coordx=substitRec(matricex,H,L,secondsx,iX);
  int coordy=substitRec(matricey,H,L,secondsy,iX);

  printf("en x:%d en y:%d\n",coordx,coordy);

  return 0;
}
