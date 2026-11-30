#include "../headers.h"

int main(){
  stringvector v = createsv();
  extract_lines("./input",&v);
  for(int i=0; i<v.size; i++) {
    printf(v.data[i]);
    printf("\n");
  }
  
  return 0;
}
