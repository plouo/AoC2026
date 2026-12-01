#include "../headers.h"

void affichetab(int* tab,int taille){
  for(int i=0; i<taille; i++){
    printf("%d,",tab[i]);
  }
  printf("\n");
}

void doubletri(intvector* v1, intvector* v2){
  for(int i=1; i<v1->size; i++){
    int j=i;
    int temp1=v1->data[i];
    int temp2=v2->data[i];
    while(j>0&&v1->data[j-1]>=temp1){
      v1->data[j]=v1->data[j-1];
      v2->data[j]=v2->data[j-1];
      j--;
    }
    v1->data[j]=temp1;
    v2->data[j]=temp2;
  }
  //affichetab(v1->data,v1->size);
  //affichetab(v2->data,v2->size);
}

int main(){
  stringvector v = createsv();
  extract_lines("./input",&v);
  for(int i=0; i<v.size; i++) {
    printf(v.data[i]);
    printf("\n");
  }
  int* tabr = (int*)malloc(sizeof(int)*(v.size));
  if(tabr==NULL){fprintf(stderr,"erreur allocation de tab"); exit(1);}
  for(int i=0; i<v.size; i++){
    tabr[i]=atoi(v.data[i]);
  }

  printf("tabr bon\n");

  intvector ids = createiv();
  intvector occ = createiv();

  printf("idr&occ bons\n");

  for(int i = 0; i<v.size; i++) {
    int j=0;
    for(;(j<ids.size)&&(ids.data[j]<tabr[i]);j++);
    /*if(ids.size!=0) {
      printf("pour tabi=%d j=%d",tabr[i],j);
      if(j<ids.size) printf("soit tabj=%d",ids.data[j]);
      if(j-1>=0) printf("et tabj-1=%d",ids.data[j-1]);
      if(j+1<ids.size) printf("et tabj+1=%d",ids.data[j+1]);  
      printf("\n");
    } else printf("trop petit\n");*/
    if(j<ids.size&&ids.data[j]==tabr[i]){
      occ.data[j]++;
      printf("incr\n");
    }else {
      printf("push\n");
      pushiv(&ids,tabr[i]);
      pushiv(&occ,1);
      doubletri(&ids,&occ);
    }
  }
  doubletri(&occ,&ids);
  int fin=ids.size-1;
  printf("premier: %d avec %d\n deuième: %d avec %d\n troisième: %d avec %d\n",ids.data[fin],occ.data[fin],ids.data[fin-1],occ.data[fin-1],ids.data[fin-2],occ.data[fin-2]);
  return 0;
}
