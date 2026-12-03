#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "fichiers.h"
#include "vector.h"


bool corners(stringvector map, int xcorner, int ycorner, int square_size);


int main(void)
{
    stringvector map = createsv(); 
    printf("file...");
    extract_lines2("input.txt",&map);
    printf("\n[]\n");
    int len = map.size;
    int c = 0;
    for(int i = len; i>=2; i--)
    {
        for(int x = 0; x<= len-i; x++)
        {
            for(int y = 0; y<= len-i; y++)
            {
                if(corners(map,x,y,i))
                    c++;
            }
        }
    }
    printf("%d",c);
    return 0;
}


bool corners(stringvector map, int xcorner, int ycorner, int square_size)
{
    return map.data[xcorner][ycorner] == '#'&& map.data[xcorner+square_size-1][ycorner] == '#' && map.data[xcorner][ycorner+square_size-1] == '#' && map.data[xcorner+square_size-1][ycorner+square_size-1] == '#';
}