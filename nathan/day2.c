#include "../headers.h"

int main(){
  stringvector v = createsv();
  extract_lines("./input",&v);
  for(int i=0; i<v.size; i++) {
    printf(v.data[i]);
    printf("\n");
  }

  
  char* template = "roygbv";

  char* arranged = "rvbgoy";
  
  int tabreste[6];
  for(int i = 0; i<strlen(v.data[0]); i++){
    int j = 0;
    for(; j<6&&arranged[j]!=v.data[0][i]; j++);
    tabreste[j]++;
  }

  int i=0;
  int j=0;
  int n=0;

  affichetab(tabreste,6);

  while(j<6){
    if(tabreste[j]>0&&j!=0){
       n+=5;
       tabreste[j]--;
       printf("saut de 5 pour arriver à %c pour n=%d\n",arranged[j],n);
    } else if(j!=0) n--;
    while(tabreste[j]>0){
      tabreste[j]--;
      n+=6;
      printf("saut de 6 pour arriver à %c pour n=%d\n",arranged[j],n);
    }
    i=j;
    j++;
  }
  printf("%d\n",n);

  return 0;
}

/*while((template[j])!=v.data[0][i]){
      j++;
      j=j % 6;
      n++;
      printf("j=%d et template[j]=%c pour data[i]=%c\n",j,template[j],v.data[0][i]);
    }
    j++;
    n++;
    j=j%6;
    i++;*/
