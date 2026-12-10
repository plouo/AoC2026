#include "../headers.h"

typedef unsigned long long int uint64;

int smallest(stringvector tab,int** matrice,int x,int y){
  char** data=tab.data;
  int res=-1;
  if(data[y-1][x]=='.'){
    if(matrice[y-1][x]!=0&&(matrice[y-1][x]<res||res==-1)) res=matrice[y-1][x];
  }
  if(data[y+1][x]=='.'){
    if(matrice[y+1][x]!=0&&(matrice[y+1][x]<res||res==-1)) res=matrice[y+1][x];
  }
  if(data[y][x-1]=='.'){
    if(matrice[y][x-1]!=0&&(matrice[y][x-1]<res||res==-1)) res=matrice[y][x-1];
  }
  if(data[y][x+1]=='.'){
    if(matrice[y][x+1]!=0&&(matrice[y][x+1]<res||res==-1)) res=matrice[y][x+1];
  }
  if(res==-1) printf("ERREUR SMALLEST\n");
  return res+1;
}

void propage(stringvector tab,int** matrice, int x, int y){
  //printf("propage x:%d y:%d\n",x,y);
  int H=tab.size;
  int L=strlen(tab.data[0]);
  char** data=tab.data;
  int cost=matrice[y][x];
  if(data[y-1][x]=='.'){
    if(matrice[y-1][x]>cost+1||matrice[y-1][x]==0) {
      matrice[y-1][x]=cost+1;
      propage(tab,matrice,x,y-1);
    }
  }
  if(data[y+1][x]=='.'){
    if(matrice[y+1][x]>cost+1||matrice[y+1][x]==0) {
      matrice[y+1][x]=cost+1;
      propage(tab,matrice,x,y+1);
    }
  }
  if(data[y][x-1]=='.'){
    if(matrice[y][x-1]>cost+1||matrice[y][x-1]==0) {
      matrice[y][x-1]=cost+1;
      propage(tab,matrice,x-1,y);
    }
  }
  if(data[y][x+1]=='.'){
    if(matrice[y][x+1]>cost+1||matrice[y][x+1]==0) {
      matrice[y][x+1]=cost+1;
      propage(tab,matrice,x+1,y);
    }
  }
}

int path(stringvector tab){
  int H=tab.size;
  int L=strlen(tab.data[0]);
  int** matrice=(int**)malloc(sizeof(int*)*H);
  for(int i=0;i<H;i++){
    int* ligne=(int*)malloc(sizeof(int)*L);
    for(int j=0; j<L; j++) ligne[j]=0;
    matrice[i]=ligne;
  }
  for(int i=0; i<H;i++){
    for(int j=0;j<L;j++){
      if(tab.data[i][j]=='@'){
        //printf("propage i:%d j:%d commence\n",i,j);
        propage(tab,matrice,j,i);
        //printf("propage i:%d j:%d termine\n",i,j);
      }
    }
  }
  /*for(int i=0; i<H; i++){
    affichetab(matrice[i],L);
  }*/
  int res=0;
  for(int i=0; i<H;i++){
    for(int j=0;j<L;j++){
      //printf("j'essaie d'accéder tab[%d][%d] pour L:%d H:%d len:%d\n",i,j,L,H,strlen(tab.data[i]));
      //printf("tab.data[i]: %s\n",tab.data[i]);
      if(tab.data[i][j]=='\0') printf("fin de chaine\n");
      if(tab.data[i][j]=='S'){
        printf("smallest i:%d j:%d commence\n",i,j);
        res+=smallest(tab,matrice,j,i);
        //printf("smallest i:%d j:%d termine\n",i,j);
      }
    }
  }
  printf("res:%d\n",res);
  return res;
}

int main(void){
  stringvector v = createsv();
  extract_lines("./input",&v);
  int count=0;
  for(int i=0; i<v.size; i++) {
    if(strlen(v.data[i])==0) count++;
    printf(v.data[i]);
    printf("\n");
  }
  count++;
  printf("-----------------------\n");
  stringvector* tabs=(stringvector*)malloc(sizeof(stringvector)*count);
  int j=0;
  stringvector tab=createsv();
  for(int i=0; i<v.size; i++){
    if(strlen(v.data[i])==0) {
      tabs[j]=tab;
      tab=createsv();
      j++;
    } else  pushsv(&tab,v.data[i]);
  }
  tabs[j]=tab;

  uint64 res=1;
  for(int n=0; n<count; n++){
    res=res*path(tabs[n]);
  }

  printf("Le résultat est: %llu\n",res);

  return 0;
}
