#include "Fidelity.h"
#include <assert.h>
#include <stdio.h>

static void near(float a,float b) { assert(fabsf(a-b)<.00001f); }
int main(void) {
    Game g;
    for(int run=2;run<=4;run++) {
        resetGame(&g,123,.8875f,3);
        assert(!skyValue(&g) && menuValue(&g)==3);
        assert(flap(&g));
        for(int i=1;i<=run;i++) {
            g.count=1;
            g.pipes[0]=(Pipe){g.distance+BIRD_X,g.y,.45f,false};
            advance(&g,.001f);
            assert(skyValue(&g)==i && menuValue(&g)==3);
        }
        g.y=GROUND;
        g.velocity=-1;
        advance(&g,.01f);
        assert(g.phase==Dying && menuValue(&g)==3);
        advance(&g,2.01f);
        assert(g.phase==Over && skyValue(&g)==run && menuValue(&g)==(run>3?run:3));
        resetGame(&g,123,.8875f,menuValue(&g));
        assert(!skyValue(&g) && menuValue(&g)==(run>3?run:3));
    }
    puts("PASS first point, lower/tied/higher runs, delayed commit, retry");
    Trail r={.rng=42};
    clearTrail(&r);
    stepTrail(&r,&g,0,.01f);
    assert(r.active && r.pulse && r.change>=.2 && r.change<=1 && r.blink>=.1 && r.blink<=.4);
    Sample a=r.p[0];
    near(a.x,.238f); near(a.y,-.035f);
    near(a.vx,.65f*cosf(-25*M_PI/180)); near(a.vy,.65f*sinf(-25*M_PI/180));
    stepTrail(&r,&g,.01,.01f);
    near(r.p[1].vy,a.vy-.055f);
    near(r.p[1].y,a.y+(a.vy-.055f)*.01f);
    assert(r.count==2);
    stepTrail(&r,&g,.02,.01f);
    assert(r.count==3);
    near(ribbonWidth((Sample){.width=1,.phase=.45f}),0);
    near(ribbonWidth((Sample){.width=1,.phase=.6f}),-1);
    puts("PASS hover gates, origin, velocity, gravity, spacing and signed width");
    r.pulse=false;
    stepTrail(&r,&g,.03,.01f);
    assert(!r.p[0].width);
    int visible=0,off=0;
    for(int i=3;i<3600;i++) {
        advance(&g,1.f/60);
        Game before=g;
        stepTrail(&r,&g,i/60.,1.f/60);
        assert(!memcmp(&before,&g,sizeof g));
        assert(r.count<=Samples && r.next<Impacts);
        if(r.p[0].width) visible++; else off++;
    }
    assert(visible && off && r.count==Samples && r.lastHit>0);
    puts("PASS intermittent emission, splash creation, bounded storage and gameplay isolation");
    clearTrail(&r);
    assert(!r.count && !r.next);
    for(int i=0;i<Impacts;i++) assert(!r.hits[i].life);
    g.phase=Dying;
    g.death=g.time;
    g.y=GROUND;
    r.pulse=true;
    r.blink=100;
    stepTrail(&r,&g,60,.01f);
    near(r.p[0].vx,2.25f);
    stepTrail(&r,&g,60.01,.01f);
    assert(r.next && r.hits[0].size>=.07f && r.hits[0].size<=.1f);
    int n=r.next;
    g.time+=1.01;
    stepTrail(&r,&g,60.25,.24f);
    near(r.p[0].vx,-2.55f);
    assert(r.next==n && !r.hits[0].life);
    puts("PASS restart clearing, death velocity, splash size, expiry and cutoff");
}
