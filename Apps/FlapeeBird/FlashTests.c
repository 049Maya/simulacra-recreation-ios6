#include "Flash.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void) {
    for(int rate=30;rate<=120;rate*=2) for(int pipe=0;pipe<2;pipe++) {
        Game g;
        resetGame(&g,1,.8875f,0);
        assert(!deathAlpha(&g) && flap(&g));
        if(pipe) {
            g.count=1;
            g.pipes[0]=(Pipe){BIRD_X+.1f,-.4f,.3f,false};
        } else g.y=GROUND,g.velocity=-1;
        float dt=1.f/rate;
        for(int i=0;g.phase==Flying;i++) {
            assert(i<10 && !deathAlpha(&g));
            advance(&g,dt);
        }
        assert(deathAlpha(&g)==1);
        double start=g.death;
        for(int i=1;i<=rate*3;i++) {
            advance(&g,dt);
            double x=fmax(0,1-2.5*i/rate);
            assert(g.death==start && fabs(deathAlpha(&g)-x*x)<1e-6);
        }
        assert(g.phase==Over && !deathAlpha(&g));
    }
    Game stalled={.phase=Dying};
    assert(deathAlpha(&stalled)==1);
    advance(&stalled,2.1f);
    assert(stalled.phase==Over && !deathAlpha(&stalled));
    puts("PASS both deaths, fade curve, expiry and no retrigger at 30/60/120 Hz");
}
