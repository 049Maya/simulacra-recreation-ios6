#include "AudioSelection.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    for(int n=2;n<=3;n++) {
        unsigned used=0;
        for(int cycle=0;cycle<10000;cycle++) {
            unsigned seen=0;
            for(int j=0;j<n;j++) {
                int i=pick(&used,n);
                assert(i>=0 && i<n && !(seen&(1u<<i)));
                seen|=1u<<i;
            }
            assert(seen==(1u<<n)-1);
        }
    }
    puts("PASS 10000 complete cycles each for two and three variants");
}
