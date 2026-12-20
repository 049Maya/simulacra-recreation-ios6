// Stage 2.1 native adaptation of Game 31 ordinary presentation. See Credits.txt.
#pragma once
#include "Game.h"
#include <math.h>
#include <string.h>

static inline int menuValue(const Game *g) { return g->best; }
static inline int skyValue(const Game *g) { return g->score; } // zero means detached

enum { Samples=50, Impacts=50 };
typedef struct { float x,y,vx,vy,width,phase; bool crossed; } Sample;
typedef struct { float x,size,life; } Impact;
typedef struct {
    Sample p[Samples];
    Impact hits[Impacts];
    int count,next;
    uint32_t rng;
    bool active,pulse;
    double change,blink,lastHit,soundHit;
    float lastX,lastY,flow;
} Trail;

static inline void clearTrail(Trail *r) {
    // The Java restart resets deadlines, retaining both gates and material phase.
    *r=(Trail){.rng=r->rng,.active=r->active,.pulse=r->pulse,.flow=r->flow,.soundHit=-1,.lastHit=-1};
}
static inline float noise01(Trail *r) {
    r->rng=r->rng*1664525u+1013904223u;
    return (r->rng>>8)/16777216.f;
}
static inline float ribbonWidth(Sample p) {
    float t=p.phase-floorf(p.phase);
    float wave=t<.4f?1:t<.5f?1-20*(t-.4f):t<.9f?-1:-1+20*(t-.9f);
    return p.width*wave;
}
static inline void insertPoint(Trail *r,int i,Sample s) {
    if(r->count<Samples) r->count++;
    memmove(r->p+i+1,r->p+i,(r->count-i-1)*sizeof(Sample));
    r->p[i]=s;
}
static inline void stepTrail(Trail *r,const Game *g,double time,float dt) {
    for(int i=0;i<Impacts;i++) r->hits[i].life=fmaxf(0,r->hits[i].life-dt);
    if(time>=r->change) {
        r->active=!r->active;
        r->change=time+(r->active?.2+.8*noise01(r):.3+.5*noise01(r));
    }
    if(time>=r->blink) {
        r->pulse=!r->pulse;
        r->blink=time+(r->pulse?.1+.3*noise01(r):.05+.05*noise01(r));
    }
    bool dying=g->phase>=Dying;
    if(dying) r->active=true;
    float width=0;
    if(r->active && r->pulse) {
        float pick=noise01(r)*16;
        width=(pick<10?.015f:pick<15?.01f:.025f)+.005f*sinf(2*M_PI*time/.09);
    }
    float angle=(dying?-tilt(g):tilt(g)-10)*M_PI/180;
    float speed=(dying?2.1f:.5f)+.15f+.3f*sinf(2*M_PI*time);
    Sample head={g->distance+BIRD_X-.022f,g->y-.035f,speed*cosf(angle),
                 speed*sinf(angle),width,(float)time,false};
    if(!r->count) {
        r->p[0]=r->p[1]=head;
        r->count=2;
        return;
    }
    head.phase=r->p[0].phase;
    head.crossed=r->p[0].crossed;
    r->p[0]=head;
    if(hypotf(head.x-r->p[1].x,head.y-r->p[1].y)>.005f) {
        head.phase=time;
        head.crossed=false;
        insertPoint(r,0,head);
    }
    for(int i=1;i<r->count;i++) {
        Sample a=r->p[i-1],b=r->p[i];
        if(hypotf(a.x-b.x,a.y-b.y)>.115f)
            insertPoint(r,i,(Sample){(a.x+b.x)/2,(a.y+b.y)/2,(a.vx+b.vx)/2,
                fmaxf(a.vy,b.vy),(a.width+b.width)/2,(a.phase+b.phase)/2,a.crossed||b.crossed});
    }
    r->flow+=dt*5;
    bool allowed=time-r->lastHit>.05;
    for(int i=0;i<r->count;i++) {
        Sample *p=&r->p[i];
        if(i) {
            p->vy-=5.5f*dt;
            p->x+=p->vx*dt;
            p->y+=p->vy*dt;
            p->phase+=dt*.4f;
        }
        if(p->crossed || !p->width || p->y>=GROUND) continue;
        p->crossed=true;
        if(!dying) r->soundHit=time;
        if(dying && g->time-g->death>1) continue;
        if(!allowed && hypotf(p->x-r->lastX,p->y-r->lastY)<=.01f) continue;
        r->hits[r->next]=(Impact){p->x,.07f+.03f*noise01(r),.2f};
        r->next=(r->next+1)%Impacts;
        r->lastHit=time;
        r->lastX=p->x;
        r->lastY=p->y;
    }
}
