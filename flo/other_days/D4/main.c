#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "fichiers.h"
#include "vector.h"

int pattern(char* codebar, int len);

int main(void)
{
    stringvector sv = createsv();
    extract_lines3("input.txt",&sv);

    int c = 0;
    printf("%s\n",sv.data);
    for(int i = 0; i< sv.size; i++)
    {
        char* codebar = sv.data[i];
        int len = strlen(codebar);
        if(codebar[len-1] == '\n')
        {
            codebar[len-1] = '\0';
            len -= 1;
        }
        printf("%s",codebar);
        int res = pattern(codebar,len);
        printf(",%d\n",res);
        c+=res;
    }
    printf("%d\n",c);
    return 0;
}

int pattern(char* codebar, int len)
{
    for(int l = 1; l < len; l++)
    {
        char copy[30] = {0};
        strcpy(copy,codebar);
        bool tst = true;
        for(int j = l; j < len; j++)
        {
            if(copy[(j-l)%l] == '?')
            {
                copy[(j-l)%l] = copy[j];
            }
            else if(copy[(j-l)%l] != copy[j] && copy[j] != '?')
            {
                tst = false;
                break;
            }
        }
        if(tst)
            return l;
    }
}

