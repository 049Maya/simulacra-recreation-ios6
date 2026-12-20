// Modified native translation of Game 31 ordinary play. See Resources/Credits.txt and LICENSE.
#include "Game.h"
#include <math.h>

static float draw(Game *g) {
    g->seed = 1664525u*g->seed + 1013904223u;
    return (g->seed >> 8) * (1.f/16777216.f);
}

void resetGame(Game *g, uint32_t seed, float ceiling, int best) {
    *g = (Game){.phase=Ready, .seed=seed, .best=best, .ceiling=ceiling, .cursor=1.9f};
    g->direction = draw(g)<.5f ? -1 : 1;
}

bool flap(Game *g) {
    if (g->phase>=Dying || g->time<g->nextTap) return false;
    g->phase=Flying;
    g->velocity=1;
    g->nextTap=g->time+.15;
    return true;
}

static void generate(Game *g) {
    bool second = g->score>=10;
    while (g->count<CAPACITY && (second || g->generated<10)
           && g->distance+1 >= g->cursor-PIPE_W/2) {
        if (!g->run) {
            g->direction *= -1;
            g->run=(int)(3+3*draw(g));
        }
        float offset=.1f*draw(g);
        if (draw(g)>=.5f) offset=-offset;
        float y=g->center+offset+.2f*draw(g)*g->direction;
        float gap=.3f+.1f*draw(g);
        if (!second) gap=.45f;
        g->center=fminf(1.32f-gap/2,fmaxf(.08f+gap/2,y));
        g->cursor+=second ? .6f : .9f;
        g->pipes[g->count++]=(Pipe){g->cursor,GROUND+g->center,gap,false};
        g->run--;
        g->generated++;
    }
}

static void die(Game *g) {
    g->phase=Dying;
    g->death=g->time;
    g->velocity=g->velocity>0 ? -g->velocity : 1.4f;
}

void advance(Game *g, float dt) {
    if (dt<=0 || g->phase==Over) return;
    g->time+=dt;
    if (g->phase!=Ready) {
        g->velocity-=3*dt;
        g->y=fminf(g->ceiling,g->y+g->velocity*dt);
        if (g->y<GROUND) {
            g->y=GROUND;
            if (g->phase==Flying) die(g);
        }
    }
    if (g->phase==Dying) {
        if (g->time-g->death>2) {
            g->phase=Over;
            if (g->score>g->best) g->best=g->score;
        }
        return;
    }
    // The source scrolls even while hovering.
    if (g->phase==Ready) g->cursor=g->distance+1.9f;
    g->distance+=.4f*dt;
    generate(g);
    float bird=g->distance+BIRD_X;
    bool hit=false;
    int kept=0;
    for (int i=0;i<g->count;i++) {
        Pipe p=g->pipes[i];
        if (fabsf(p.x-bird)<=PIPE_W/2-.06f+BIRD_W/2 &&
            fabsf(g->y-p.center)+BIRD_H/2>=p.gap/2) hit=true;
        if (!p.scored && p.x<bird) {
            p.scored=true;
            if (++g->score==10) g->cursor=g->distance+1.5f;
        }
        if (p.x+PIPE_W/2>=g->distance) g->pipes[kept++]=p;
    }
    g->count=kept;
    g->contact=hit ? g->contact+dt : 0;
    if (g->contact>.05f) die(g);
}

float tilt(const Game *g) {
    if (g->phase<Dying) return -15-50*fminf(0,g->velocity+.4f);
    float t=fmaxf(0,1-(g->time-g->death));
    return 178*t*t+2*t-180;
}

// Title demo only. Java gameStep steers before moving the camera or generating pipes.
// Play calls resetGame, discarding the demo's pipe stream and flap cooldown.
bool advanceTitle(Game *g, float dt) {
    if(dt<=0) return false;
    g->time+=dt;
    g->velocity-=3*dt;
    g->y+=g->velocity*dt;
    float target=0;
    float left=g->distance+BIRD_X-BIRD_W/2-PIPE_W/2;
    for(int i=0;i<g->count;i++) {
        Pipe p=g->pipes[i]; // stored nearest first
        if(p.x<=left) continue;
        float required=1.f/6.f+BIRD_W/2; // impulse squared / (2 * gravity), plus radius
        target=p.center-p.gap/2+BIRD_W/2+fmaxf(0,p.gap-required)/2;
        break;
    }
    bool flapped=g->y<target && flap(g);
    g->distance+=.4f*dt;
    generate(g);
    int kept=0;
    for(int i=0;i<g->count;i++)
        if(g->pipes[i].x+PIPE_W/2>=g->distance) g->pipes[kept++]=g->pipes[i];
    g->count=kept;
    return flapped;
}
