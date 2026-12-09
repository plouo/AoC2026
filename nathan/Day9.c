#include "../headers.h"

typedef unsigned long long int uint64;

int cout(char c){
    int cout;
    if(c == '|'){
        cout = 2;
    }
    else if(c == '-'){
        cout = 3;
    }
    else if(c == 'F'){
        cout = 5;
    }
    else if(c == '7'){
        cout = 7;
    }
    else if(c == 'L'){
        cout = 11;
    }
    else if(c == 'J'){
        cout = 13;
    }
    else{
        cout = 0;
    }
    return cout;
}
uint64 couttot(stringvector v){
    int facteurpos = 1;
    uint64 res = 0;
    for(int i = 0; i<v.size; i++){
        for(int j=0; j<v.size; j++){
            facteurpos += i + j*1000;
            //printf("Le facteur de position est : %d\n", facteurpos);
            //printf("Le cout est : %d\n", cout(v.data[i][j]));
            res += facteurpos*cout(v.data[i][j]);
            facteurpos = 1;
        }
    }
    return res;
}

char combo(char d1, char d2){
  if((d1=='r'&&d2=='l')||d1=='l'&&d2=='r') return '-';
  if((d1=='t'&&d2=='b')||d1=='b'&&d2=='t') return '|';
  if((d1=='t'&&d2=='l')||d1=='l'&&d2=='t') return 'J';
  if((d1=='t'&&d2=='r')||d1=='r'&&d2=='t') return 'L';
  if((d1=='b'&&d2=='r')||d1=='r'&&d2=='b') return 'F';
  if((d1=='b'&&d2=='l')||d1=='l'&&d2=='b') return '7';
  else { printf("combo impossible\n"); return d1;}
}

bool shouldConnect(char* connect, stringvector tab, int y, int x){
  printf("i:%d j:%d\n",y,x);
  int count=0;
  if(y-1>=0&&x<strlen(tab.data[y-1])&&(charin("|F7",tab.data[y-1][x]))){
    printf("à bas de %c\n",tab.data[y-1][x]);
    if(count==0){
      *connect='t';
    } else if(count==1){
      *connect=combo(*connect,'t');
    }
    count++;
  }
  if(y+1<tab.size&&x<strlen(tab.data[y+1])&&(charin("|LJ",tab.data[y+1][x]))){
    printf("à haut de %c\n",tab.data[y+1][x]);
    if(count==0){
      *connect='b';
    } else if(count==1){
      *connect=combo(*connect,'b');
    }
    count++;
  }
  if(x+1<strlen(tab.data[y])&&(charin("-7J",tab.data[y][x+1]))){
    printf("à gauche de %c\n",tab.data[y][x+1]);
    if(count==0){
      *connect='r';
    } else if(count==1){
      *connect=combo(*connect,'r');
    }
    count++;
  }
  if(x-1>=0&&(charin("-FL",tab.data[y][x-1]))){
    printf("à droite de %c\n",tab.data[y][x-1]);
    if(count==0){
      *connect='l';
    } else if(count==1){
      *connect=combo(*connect,'l');
    }
    count++;
  }
  return count==2;
}

bool couldConnect(char* connect, stringvector tab, int y, int x){
  //printf("i:%d j:%d\n",y,x);
  int count=0;
  if(y-1>=0&&x<strlen(tab.data[y-1])&&(charin("|F7.",tab.data[y-1][x]))){
    //printf("à bas de %c\n",tab.data[y-1][x]);
    if(count==0){
      *connect='t';
    } else if(count==1){
      *connect=combo(*connect,'t');
    }
    count++;
  }
  if(y+1<tab.size&&x<strlen(tab.data[y+1])&&(charin("|LJ.",tab.data[y+1][x]))){
    //printf("à haut de %c\n",tab.data[y+1][x]);
    if(count==0){
      *connect='b';
    } else if(count==1){
      *connect=combo(*connect,'b');
    }
    count++;
  }
  if(x+1<strlen(tab.data[y])&&(charin("-7J.",tab.data[y][x+1]))){
    //printf("à gauche de %c\n",tab.data[y][x+1]);
    if(count==0){
      *connect='r';
    } else if(count==1){
      *connect=combo(*connect,'r');
    }
    count++;
  }
  if(x-1>=0&&(charin("-FL.",tab.data[y][x-1]))){
    //printf("à droite de %c\n",tab.data[y][x-1]);
    if(count==0){
      *connect='l';
    } else if(count==1){
      *connect=combo(*connect,'l');
    }
    count++;
  }
  return count==2;
}

void resolve(stringvector tab){
  int count=0;
  int oldLargeCount=-1;
  while(oldLargeCount<count){
    oldLargeCount=count;
    int oldCount=count-1;
    while(oldCount<count){
      oldCount=count;
      for(int i=0; i<tab.size; i++){
        int len=strlen(tab.data[i]);
        for(int j=0; j<len; j++){
          if(tab.data[i][j]!='.') continue;
          char connect;
          if(shouldConnect(&connect,tab,i,j)){
            count++;
            tab.data[i][j]=connect;
            printf("should i:%d j:%d char:%c\n",i,j,connect);
          }
        }
      }
    }
    printf("TOUR DE COULD\n");
    for(int i=0; i<tab.size; i++){
      int len=strlen(tab.data[i]);
      for(int j=0; j<len; j++){
        if(tab.data[i][j]!='.') continue;
        char connect;
        if(couldConnect(&connect,tab,i,j)){
          count++;
          tab.data[i][j]=connect;
          printf("could i:%d j:%d char:%c\n",i,j,connect);
        }
      }
    }
  }
}

int main(void){
  stringvector v = createsv();
  extract_lines("./input",&v);
  for(int i=0; i<v.size; i++) {
    printf(v.data[i]);
    printf("\n");
  }
  printf("-----------------------\n");

  resolve(v);

  for(int i=0; i<v.size; i++) {
    printf(v.data[i]);
    printf("\n");
  }

  printf("cout total: %llu\n",couttot(v));

  return 0;
}
