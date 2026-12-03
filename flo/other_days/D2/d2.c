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
    int eachletter[256] = {0};
    char prec = 'v';
    int total = 0;
    for(int i = 0; i < len; i++){
        total ++;
        eachletter[str[i]]++;
    }
    int pos = 5;
    int diff = 6*(eachletter['r']);
    total -= eachletter['r'];

    while(total > 0)
    {
        printf("%c:",prec);
        if(eachletter[prec] != 0)
        {
            diff+=5;
            t += 6*(eachletter[prec]-1);
        }
        else
        {
            diff --;
        }
        total -= eachletter[prec];
        pos += 5;
        if(pos >= 6)
        {
            pos -= 6;
        }
        prec = ordre[pos];
        printf("%d %d\n",diff,t);
    }

    t+=diff;
    printf("%d",t);
    free(str);

    return 0;
}