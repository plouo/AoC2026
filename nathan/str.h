bool charin(char* string, char c){
  int i=0;
  while(string[i]!='\0'&&string[i]!=c) i++;
  return string[i]==c;
}

bool isint(char* string){
  int i=0;
  while(string[i]!='\0'&&charin("-+0123456789",string[i])) i++;
  return string[i]=='\0';
}

int ctoint(char c){
  if(c=='0') return 0;
  if(c=='1') return 1;
  if(c=='2') return 2;
  if(c=='3') return 3;
  if(c=='4') return 4;
  if(c=='5') return 5;
  if(c=='6') return 6;
  if(c=='7') return 7;
  if(c=='8') return 8;
  if(c=='9') return 9;
}

int stoint(char* string){
  int i=0;
  int res=0;
  int sign=1;
  if(charin("+-",string[0])){
    if(string[0]=='-') sign=-1;
    i++;
  }
  while(string[i]!='\0'){
    res=res*10+ctoint(string[i]);
    i++;
  }
  res=res*sign;
  return res;
}

bool sinsv(stringvector v,char* s){
  int i=0;
  for(; i<v.size&&(strcmp(v.data[i],s)!=0);i++);
  return i<v.size;
}
