

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fichiers.h"
#include "vector.h"


int pattern(char* codebar, int len);

int main(void)
{
    stringvector sv = createsv();
    extract_lines2("input2.txt",&sv);

    int c = 0;
    for(int i = 0; i< sv.size; i++)
    {
        char* cv = sv.data[i];
        int clen = strlen(cv);
        int nbdiff = 0;
        int nbl = 0;
        char tab1[30] = {0};
        int primary = 0;
        for(int j = 0; j < clen; j++)
        {
            if(cv[j] == '\n')
            {
                cv[j] = '\0';
                break;
            }
            if(cv[j] != '?')
            {
                nbl ++;
                if(tab1[cv[j]-'a'] == 0)
                {
                    tab1[cv[j]-'a'] = 1;
                    nbdiff++;
                }
                else if(primary == 0)
                    primary = j;
            }
        }
        printf("%s : %d, %d\n",cv,nbl,nbdiff);
        printf("primary : ");
        for(int j = 0; j<primary;j++){putchar(cv[j]);}
        putchar('\n');

        if(nbdiff == 0 || nbdiff == 1)
        {
            c+= strlen(cv);
            continue;
        }


    }
    printf("%d\n",c);

    return 0;
}
