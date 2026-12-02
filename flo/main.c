#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fichiers.h"
#include "vector.h"
#define max_char 1024

int main(void)
{
    FILE* file = fopen("input.txt","r");
    if(file == NULL)
    {
        fprintf(stderr,"erreur, ouverture de fichier au chemin:  %s\n","input.txt");
    }
    char* str = malloc(max_char);
    char * res = fgets(str,max_char,file);
    fclose(file);
    printf("%s\n",str);
    int len = strlen(str);
    int t = 0;
    char* ordre = "roygbvroygbv";
    char prec = 'r';

    for(int i = 0; i< len; i++)
    {
        char c = str[i];
        if(prec == c){
            t += 6;
        }
        else{
        int j = 0;
        while (prec!= ordre[j]){j++;}
        int k = 0;
        while(c!= ordre[j+k]){k++;}
        prec = c;
        t += k;
        }
    }
    printf("%d",t);
    free(str);

    return 0;
}