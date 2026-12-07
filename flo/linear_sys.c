#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


typedef int** matrix;

void add(int* l1, int* l2,int cl1, int cl2, int l)
{
    for(int i = 0; i<l; i++)
    {
        l2[i] = (cl1* l1[i]) + (cl2 * l2[i]);
    }
}

void swap_val(int* tab, int i, int j)
{
    int temp = tab[i];
    tab[i] = tab[j];
    tab[j] = temp;
}


void swap_line(int** tab, int i, int j)
{
    int* temp = tab[i];
    tab[i] = tab[j];
    tab[j] = temp;
}

bool meme_signe(int a, int b)
{
    return a*b > 0;
}

void pivot_gauss(matrix m,int* tab, int h, int l)
{
    for(int i = 0; i< h; i++)
    {
        int j = i;
        while(j<h && m[j][i]==0){j++;}
        int p = j;
        j++;

        while(j<h)
        {
            if(m[j][i] != 0)
            {
                int cl1 = 1;
                int cl2 = 1;
                if(!meme_signe(m[p][i],m[j][i]))
                    cl1 = -1;
                if(abs(m[p][i]) > abs(m[j][i]))
                    cl2 *= 2;
                else if(abs(m[p][i]) < abs(m[j][i]))
                    cl1 *= 2;
                
                add(m[p],m[j],cl1,cl2,l);
                tab[j] = cl1* tab[p] + cl2 * tab[j];
            }
        }
        swap_line(m,i,p);
        swap_val(tab,i,p);
        
    }
}

