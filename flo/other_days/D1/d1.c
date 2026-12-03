#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "fichiers.h"
#include "vector.h"

int main(void)
{
    stringvector sv = createsv();
    intvector vi = createiv();
    extract_lines("input.txt",&sv,4);
    int max = 0;
    for(int i =0; i< sv.size; i++)
    {
        int num = atoi(sv.data[i]);
        if(num>max)
            max = num;
        pushiv(&vi,num);
    }
    int* tab = calloc(max,sizeof(int));
    for(int i = 0; i< vi.size;i++)
    {
        tab[vi.data[i]]++;
    }
    int min_i[] = {0,0,0};
    for(int i = 0; i < max; i++)
    {
        if(tab[i] == 0)
            continue;
        if(tab[i] < tab[min_i[0]])
        {
            min_i[2] = min_i[1];
            min_i[1] = min_i[0];
            min_i[0] = i; 
        }
        else if(tab[i] < tab[min_i[1]])
        {
            min_i[2] = min_i[1];
            min_i[1] = i;
        }
        else if(tab[i] < tab[min_i[2]])
        {
            min_i[2] = i; 
        }
    }
    printf("%d,%d,%d,%d\n",min_i[0],min_i[1],min_i[2],min_i[0]*min_i[1]*min_i[2]);
    return 0;
}