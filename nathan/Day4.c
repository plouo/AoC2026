#include "../headers.h"

int main(void) {
  stringvector v = createsv();
  extract_lines("./input",&v);
  for(int i=0; i<v.size; i++) {
    printf(v.data[i]);
    printf("\n");
  }
    printf("-----------------------\n");

  int count = 0;

  for(int i = 0; i<v.size; i++){
    int len = strlen(v.data[i]);
    charvector pattern = createcv();
    for(int j=0; j<len; j++) pushcv(&pattern, v.data[i][j]);
    /*int j = 0;
    while(j<len&&v.data[i][j]=='?')j++;
    if(j>=len) continue;
    v.pushcv(&pattern, v.data[i][j])*/

    bool works=true;

    int min=pattern.size;

    while(pattern.size>1){
      int newsize=pattern.size-1;
      //printf("taille évaluée: %d\n",newsize);
      for(int j=0; j<len; j++){
        //printf("comp data:%c to pattern:%c\n",v.data[i][j],pattern.data[j%newsize]);
        if(v.data[i][j]=='?'||pattern.data[j%newsize]==v.data[i][j]);
        else if(pattern.data[j%newsize]=='?'){
          pattern.data[j%newsize]=v.data[i][j];
        } else works=false;
      }
      pattern.size-=1;
      if(works){
        min=pattern.size;
        //printf("works\n");
      } else //printf("doesnt\n");
      for(int j=0; j<pattern.size; j++){
        pattern.data[j]=v.data[i][j];
      }
      works=true;
    }
    if(min>0&&min<pattern.capacity){
      pattern.data[min]='\0';
    } else pushcv(&pattern, '\0');

    printf("%s %d\n",pattern.data,min);

    count+=min;
  }

  printf("%d\n",count);

  return 0;
}
