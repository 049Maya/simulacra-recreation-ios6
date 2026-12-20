#include "Game.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#define near(a,b) assert(fabsf((a)-(b))<.0001f)

static Game start(void) {
    Game g;
    resetGame(&g,42,.8875f,4);
    assert(flap(&g));
    return g;
}

int main(void) {
    Game g;
    resetGame(&g,42,.8875f,4);
    for(int i=0;i<1200;i++) advance(&g,1.f/60);
    assert(g.phase==Ready && !g.generated && !g.score);
    assert(flap(&g));
    advance(&g,.1f);
    near(g.velocity,.7f); near(g.y,.07f);
    assert(!flap(&g));
    advance(&g,.05f);
    near(g.y,.0975f); assert(flap(&g)); near(g.velocity,1.f);
    g.y=g.ceiling;
    advance(&g,.02f); near(g.y,.8875f);
    puts("PASS hover, first tap, variable delta, cooldown and ceiling");

    g=start();
    g.y=GROUND; g.velocity=0;
    advance(&g,.01f);
    assert(g.phase==Dying && !flap(&g));
    near(g.y,GROUND); near(g.velocity,1.4f);
    advance(&g,2); assert(g.phase==Dying);
    advance(&g,.01f); assert(g.phase==Over && g.best==4);
    near(tilt(&g),-180.f);
    puts("PASS ground, death impulse, retry delay, retained best");

    g=start();
    g.pipes[0]=(Pipe){BIRD_X+.1f,.4f,.3f,false};
    g.count=1;
    advance(&g,.05f); assert(g.phase==Flying);
    g.pipes[0].center=g.y;
    advance(&g,.01f); near(g.contact,0.f);
    g.pipes[0].center=.4f;
    advance(&g,.05f); assert(g.phase==Flying);
    advance(&g,.001f); assert(g.phase==Dying && g.velocity<0);
    puts("PASS strict collision grace, clear frame and upward impact");

    g=start();
    g.count=1;
    g.pipes[0]=(Pipe){BIRD_X+.4f*.01f,0,.45f,false};
    advance(&g,.01f); assert(!g.score);
    advance(&g,.01f); advance(&g,.01f); assert(g.score==1);
    puts("PASS strict center crossing and single award");

    g=start();
    float previous=0;
    int seen=0;
    // Isolate procedural progression by steering to the closest pipe every frame.
    for(int i=0;i<12000 && g.score<60;i++) {
        float closest=100;
        for(int j=0;j<g.count;j++) {
            float d=fabsf(g.pipes[j].x-g.distance-BIRD_X);
            if (d<closest) { closest=d; g.y=g.pipes[j].center; }
        }
        g.velocity=0;
        advance(&g,1.f/60);
        assert(g.phase==Flying && g.count<CAPACITY);
        if (seen==g.generated) continue;
        Pipe p=g.pipes[g.count-1];
        seen++;
        assert(p.center-p.gap/2>=GROUND+.07999f && p.center+p.gap/2<=GROUND+1.32001f);
        if (seen==1) { near(p.x,2.8f); near(p.center,-.295f); }
        if (seen<=10) {
            near(p.gap,.45f);
            if (seen>1) near(p.x-previous,.9f);
        } else {
            assert(g.score>=10 && p.gap>=.3f && p.gap<=.4f);
            if (seen==11) assert(p.x-previous>1.84f && p.x-previous<1.85f);
            else near(p.x-previous,.6f);
        }
        previous=p.x;
    }
    assert(g.score==60);
    printf("PASS seeded progression through 10, 20 and 60 points (%d pipes)\n",seen);
    g.y=GROUND; g.velocity=0;
    advance(&g,.01f); advance(&g,2.1f);
    assert(g.best==60);
    resetGame(&g,43,.8875f,g.best);
    assert(g.best==60 && !g.score && !g.count && g.phase==Ready);
    puts("PASS best increase and clean restart");
}
