#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>


uint64_t to_num(char* ch)
{
    uint64_t l = 0; 
    for(int i =0; ch[i] != '\0';i++)
    {
        uint64_t lt = ch[i];
        l = (l << 8) | lt;
    }
    return l;
}



int main(void)
{
    printf("%llu\n",to_num("PRCKNB"));
    return 0;
}