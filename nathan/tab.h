void affichetab(int* tab,int taille){
  //affiche le tableau x1,x2,...,xn,
  for(int i=0; i<taille; i++){
    printf("%d,",tab[i]);
  }
  printf("\n");
}

void doubletri(intvector* v1, intvector* v2){
  //Trie v1 et v2 selon v1, remplacer v2 par NULL pour un tri simple
  for(int i=1; i<v1->size; i++){
    int j=i;
    int temp1=v1->data[i];
    if(v2!=NULL) int temp2=v2->data[i];
    while(j>0&&v1->data[j-1]>=temp1){
      v1->data[j]=v1->data[j-1];
      if(v2!=NULL) v2->data[j]=v2->data[j-1];
      j--;
    }
    v1->data[j]=temp1;
    if(v2!=NULL) v2->data[j]=temp2;
  }
}
