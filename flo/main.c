#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "fichiers.h"
#include "vector.h"
#define debug printf("d\n")

bool corners(stringvector map, int xcorner, int ycorner,int vx, int vy);


int main(void)
{
    stringvector map = createsv(); 
    printf("file...");
    extract_lines2("input.txt",&map);
    printf("\n[]\n");
    int len = map.size;
    int c = 0;
    for(int i = 1; i<len; i++)
    {
        for(int k = 0;k<len;k++)
        {
            int vx = i;
            int vy = k;
            //printf("%d,%d\n",i,k);
            int correc = vy;
            for(int x = 0+correc; x< len-i; x++)
            {
                for(int y = 0; y< len-(vx+vy); y++)
                {
                    if(corners(map,x,y,vx,vy))
                        c++;
                }
            }
        }
    }
    printf("%d",c);
    return 0;
}


bool corners(stringvector map, int xcorner, int ycorner,int vx, int vy)
{
    return map.data[xcorner][ycorner] == '#'&& map.data[xcorner+vx][ycorner+vy] == '#' && map.data[xcorner-vy][ycorner+vx] == '#' && map.data[xcorner+vx-vy][ycorner+vx+vy] == '#';
}