#include <stdlib.h>
// Match Java's rounded random index, clamped at the final slot.
static int pick(unsigned *used,int n) {
    if(*used==(1u<<n)-1) *used=0;
    int i;
    do {
        i=(arc4random_uniform(2*n)+1)/2;
        if(i==n) --i;
    } while(*used & (1u<<i));
    *used|=1u<<i;
    return i;
}
