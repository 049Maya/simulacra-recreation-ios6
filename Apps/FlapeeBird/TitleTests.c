#include "Fidelity.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    for(int hz=30;hz<=60;hz+=30) {
        Game g;
        Trail r={.rng=7};
        resetGame(&g,123,.8875f,8);
        g.phase=Flying;
        g.cursor=1;
        clearTrail(&r);
        int flaps=0,visible=0;
        float dt=1.f/hz;
        for(int i=0;i<60*hz;i++) {
            if(advanceTitle(&g,dt)) {
                flaps++;
                r.pulse=false;
            }
            stepTrail(&r,&g,g.time,dt);
            if(!i) {
                assert(g.velocity==1 && g.y<0 && g.count==1);
                assert(fabsf(g.pipes[0].x-1.9f)<.00001f);
            }
            if(r.p[0].width && g.y>.14f) visible++;
            assert(g.phase==Flying && !g.score && g.best==8 && !g.contact);
            assert(fabsf(r.p[0].y-(g.y-.035f))<.00001f);
        }
        assert(g.generated==10 && !g.count && flaps>50 && visible);
        assert(fabsf(g.distance-24)<.002f);
        resetGame(&g,42,.8875f,g.best);
        clearTrail(&r);
        assert(g.phase==Ready && !g.distance && !g.time && !g.count && !r.count);
        advance(&g,dt);
        assert(g.y==0 && !g.velocity && !g.count && g.best==8);
        assert(flap(&g) && g.phase==Flying && g.velocity==1);
        printf("PASS %d Hz title autopilot, trail, score isolation, Play reset and first flap\n",hz);
    }
}
