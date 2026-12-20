// Native Stage 2 presentation based on Game 31. See Credits.txt and LICENSE.
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#include "Fidelity.h"
#include "Flash.h"
#import "Best.h"
#import "Soundtrack.h"

static float unit(float x) { return fminf(1,fmaxf(0,x)); }
static UIView *box(UIView *parent,CGRect frame) {
    UIView *v=[[[UIView alloc] initWithFrame:frame] autorelease];
    [parent addSubview:v];
    return v;
}
static UIImageView *sprite(UIView *parent, UIImage *art, float width) {
    UIImageView *v=[[[UIImageView alloc] initWithImage:art] autorelease];
    v.bounds=CGRectMake(0,0,width,width*art.size.height/art.size.width);
    [parent addSubview:v];
    return v;
}
static UILabel *caption(UIView *parent, CGRect frame, float size, NSString *text) {
    UILabel *v=[[[UILabel alloc] initWithFrame:frame] autorelease];
    v.backgroundColor=[UIColor clearColor];
    v.textAlignment=NSTextAlignmentCenter;
    v.font=[UIFont fontWithName:@"Gaegu-Bold" size:size] ?: [UIFont boldSystemFontOfSize:size];
    v.adjustsFontSizeToFitWidth=YES;
    v.text=text;
    [parent addSubview:v];
    return v;
}
static void pose(UIView *v,float scale,float angle) {
    scale=fmaxf(.001,scale);
    v.transform=CGAffineTransformScale(CGAffineTransformMakeRotation(angle),scale,scale);
}
@interface PlayView : UIView {
    Soundtrack *audio;
    UITouch *buttonTouch;
    Game game;
    Trail trail;
    UIImageView *strips[Samples-1],*splashes[Impacts];
    CADisplayLink *clockLink;
    CFTimeInterval last,now,menuStart,takeoff,point;
    BOOL title;
    UIImageView *sun,*props[4][9],*pipes[CAPACITY][2],*bird,*ground[2];
    UIImage *variants[4];
    UIView *flash,*panel,*heading,*play,*ready,*tutorial;
    UILabel *score,*result;
    float w,mid,floorY;
}
- (void)pause:(BOOL)paused;
@end
@implementation PlayView
- (void)restart {
    resetGame(&game,arc4random(),mid/w,loadBest([NSUserDefaults standardUserDefaults]));
    clearTrail(&trail);
    [audio gameplay:!title];
    point=-1;
}
- (void)buildScene {
    sprite(self,[UIImage imageNamed:@"background.png"],w).center=CGPointMake(w/2,mid);
    UIImage *mask=[UIImage imageNamed:@"sun.png"];
    UIGraphicsBeginImageContextWithOptions(mask.size,NO,1);
    [mask drawAtPoint:CGPointZero];
    [[UIColor colorWithRed:252/255. green:1 blue:1/255. alpha:1] setFill];
    UIRectFillUsingBlendMode((CGRect){CGPointZero,mask.size},kCGBlendModeSourceIn);
    sun=sprite(self,UIGraphicsGetImageFromCurrentImageContext(),w*.5);
    UIGraphicsEndImageContext();
    sun.alpha=.2;
    score=caption(self,CGRectMake(.1*w,mid-.5*w,.8*w,.7*w),.56*w,@"0");
    score.textColor=[UIColor whiteColor];
    NSString *names[]={@"cloud",@"mountain",@"tree",@"bush"};
    float widths[]={.275,.4,.4,.15};
    for(int j=0;j<4;j++) for(int i=0;i<9;i++) {
        NSString *name=[NSString stringWithFormat:@"%@_%d.png",names[j],1+i%3];
        props[j][i]=sprite(self,[UIImage imageNamed:name],w*widths[j]);
        if(i%2) props[j][i].transform=CGAffineTransformMakeScale(-1,1);
    }
    box(self,self.bounds).backgroundColor=[UIColor colorWithRed:124/255. green:215/255. blue:231/255. alpha:.09];
    for(int i=0;i<4;i++)
        variants[i]=[[UIImage imageNamed:[NSString stringWithFormat:@"pipe_%d.png",i+1]] retain];
    for(int i=0;i<CAPACITY;i++) {
        for(int k=0;k<2;k++) pipes[i][k]=sprite(self,variants[0],PIPE_W*w);
        pipes[i][0].transform=CGAffineTransformMakeScale(1,-1);
    }
    UIImage *texture=[UIImage imageNamed:@"piss.png"];
    for(int i=0;i<Samples-1;i++) {
        strips[i]=sprite(self,texture,1);
        strips[i].bounds=CGRectMake(0,0,1,1);
    }
    UIImage *splash=[UIImage imageNamed:@"splash1.png"];
    for(int i=0;i<Impacts;i++) splashes[i]=sprite(self,splash,1);
    bird=sprite(self,[UIImage imageNamed:@"bird.png"],BIRD_W*w);
    ground[0]=sprite(self,[UIImage imageNamed:@"ground_tile_1.png"],w);
    ground[1]=sprite(self,[UIImage imageNamed:@"ground_tile_2.png"],w);
}
- (void)buildMenu {
    ready=sprite(self,[UIImage imageNamed:@"get-ready-title.png"],w*245/288);
    ready.center=CGPointMake(w/2,mid-.55*w);
    tutorial=sprite(self,[UIImage imageNamed:@"flap-tutorial.png"],w*132/288);
    tutorial.center=CGPointMake(w/2,mid+.42*w);
    heading=sprite(self,[UIImage imageNamed:@"flapee-title.png"],w*471/512);
    float a=w*373/512,h=w*190/512,b=a*133/792;
    panel=box(self,CGRectMake((w-a)/2,mid+.05*w-h/2,a,h));
    UIView *card=box(panel,panel.bounds);
    card.backgroundColor=[UIColor colorWithRed:1 green:196/255. blue:138/255. alpha:1];
    card.layer.cornerRadius=w*21/512;
    card.clipsToBounds=YES;
    card.layer.borderWidth=2;
    UIView *bar=box(card,CGRectMake(0,0,a,b));
    bar.backgroundColor=[UIColor colorWithRed:1 green:117/255. blue:25/255. alpha:1];
    box(card,CGRectMake(0,b,a,a*5/792)).backgroundColor=[UIColor blackColor];
    caption(card,bar.bounds,22,@"YOUR SCORE");
    result=caption(card,CGRectMake(8,b,a-16,h-b),30,nil);
    play=sprite(panel,[UIImage imageNamed:@"play-button.png"],w*218/512);
    play.center=CGPointMake(a/2,h+.5*play.bounds.size.width);
    UILabel *label=caption(play,play.bounds,32,@"PLAY!");
    label.textColor=[UIColor whiteColor];
    label.shadowColor=[UIColor blackColor];
    label.shadowOffset=CGSizeMake(1,2);
}
- (void)showMenu {
    menuStart=now;
    result.text=[NSString stringWithFormat:@"%d",menuValue(&game)];
    if(!title) {
        [(UIImageView *)heading setImage:[UIImage imageNamed:@"game-over-title.png"]];
        heading.bounds=CGRectMake(0,0,w*411/512,w*411/512*263/1080);
    }
}
- (void)renderTrail {
    float v=trail.flow;
    for(int i=1;i<Samples;i++) {
        UIImageView *strip=strips[i-1];
        if(i>=trail.count) { strip.hidden=YES; continue; }
        Sample a=trail.p[i-1],b=trail.p[i];
        float dx=b.x-a.x,dy=a.y-b.y,len=hypotf(dx,dy);
        float end=v+15*len;
        float width=ribbonWidth(b);
        strip.hidden=!width || !len || (a.y<GROUND && b.y<GROUND);
        if(!strip.hidden) {
            strip.center=CGPointMake(w*((a.x+b.x)/2-game.distance),mid-w*(a.y+b.y)/2);
            // Unit image quad, with local Y along the flight segment.
            float k=w*width/len;
            strip.transform=CGAffineTransformMake(dy*k,-dx*k,dx*w,dy*w,0,0);
            float top=fminf(.99f,v);
            strip.layer.contentsRect=CGRectMake(0,top,1,fmaxf(.01f,fminf(1,end)-top));
        }
        v=end;
    }
    for(int i=0;i<Impacts;i++) {
        Impact h=trail.hits[i];
        UIImageView *s=splashes[i];
        s.hidden=h.life<=0;
        if(s.hidden) continue;
        float remaining=h.life/.2f;
        float size=w*h.size*(1-.5f*remaining*remaining);
        s.center=CGPointMake(w*(h.x-game.distance),floorY+.015*w-size*s.bounds.size.height/2);
        s.transform=CGAffineTransformMakeScale(size,size);
        s.alpha=unit(remaining/.4f);
    }
}
- (void)render {
    [self renderTrail];
    float d=game.distance,t=game.time;
    sun.center=CGPointMake(w*(.5+.4*sin(now*2*M_PI/250)),floorY-w*(.9+.4*sin(now*M_PI/230)));
    // Recycle fixed strips without consuming gameplay random draws.
    float spacing[]={.4,.3,.35,.135},speed[]={.1,.2,.5,.9};
    for(int j=0;j<4;j++) for(int i=0;i<9;i++) {
        UIView *v=props[j][i];
        float step=spacing[j],offset=d*speed[j]+(j==0?.2*t:0);
        float x=(9*step-fmodf(offset,9*step))+i*step;
        float margin=v.bounds.size.width/(2*w);
        x=fmodf(x+margin,9*step)-margin;
        float y=j ? floorY+.015*w-v.bounds.size.height/2 : floorY-w*(.68+.19*(i%4));
        v.center=CGPointMake(w*x,y);
    }
    for(int i=0;i<CAPACITY;i++) for(int k=0;k<2;k++) {
        UIImageView *v=pipes[i][k];
        v.hidden=i>=game.count;
        if(v.hidden) continue;
        Pipe p=game.pipes[i];
        UIImage *art=variants[(game.generated-game.count+i+2*k)%4];
        if(v.image!=art) v.image=art;
        v.center=CGPointMake((p.x-d)*w,mid-p.center*w+(k?1:-1)*(p.gap*w+v.bounds.size.height)/2);
    }
    float y=game.phase==Ready?.06*sin(t*2*M_PI):game.y;
    bird.center=CGPointMake(BIRD_X*w,mid-y*w);
    pose(bird,1,tilt(&game)*M_PI/180);
    for(int i=0;i<2;i++) {
        float x=i-fmodf(d,2);
        if(x<=-1) x+=2;
        ground[i].center=CGPointMake(roundf(x*w*2)/2+w/2,floorY+ground[i].bounds.size.height/2);
    }
    BOOL menu=title || game.phase==Over;
    float age=now-menuStart,exit=unit((t-.1)/.18);
    panel.hidden=heading.hidden=!menu && t>=.28;
    float enter=unit((age-.16)/.18);
    float bounce=unit((age-.34)/.25);
    float scale=enter*enter*(1+.08*(1-bounce)*(1-bounce)*sin(6*M_PI*bounce));
    pose(panel,menu?scale:(1+.1*unit(t/.1))*(1-exit*exit),
         M_PI_2*(menu?enter*enter-1:exit*exit));
    pose(play,1.02-.02*cos(age*2*M_PI/1.5),0);
    heading.center=CGPointMake(w/2,mid-w*(.62+(title?.003*sin(age*2*M_PI):0)));
    heading.alpha=menu?unit(age/(title?1:.2)):1-unit(t/.28);
    pose(heading,menu?(title?1:unit(age/.2)):1-exit*exit,menu?0:M_PI_2*exit*exit);
    float fade=game.phase==Ready?1:1-unit((now-takeoff)/.25);
    ready.alpha=menu?0:fade*unit(t/.28)*unit((1.75-t)/.25)*(t<1 || t>=1.72 || ((int)((t-1)/.12)%2));
    tutorial.alpha=menu?0:fade*unit(t-.3)*(t>1.3 && fmodf(t-1.3,.5)<.25?.5:1);
    score.alpha=!skyValue(&game)?0:.2+.6*unit(1-(now-point)/.4);
}
- (id)initWithFrame:(CGRect)frame {
    if ((self=[super initWithFrame:frame])) {
        w=frame.size.width;
        mid=frame.size.height/2;
        floorY=mid-GROUND*w;
        audio=[[Soundtrack alloc] init];
        title=YES;
        trail.rng=arc4random();
        [self buildScene];
        [self buildMenu];
        flash=box(self,self.bounds);
        flash.backgroundColor=[UIColor whiteColor];
        flash.userInteractionEnabled=NO;
        flash.hidden=YES;
        [self restart];
        game.phase=Flying;
        game.cursor=1.f;
        [self showMenu];
        [self render];
        clockLink=[CADisplayLink displayLinkWithTarget:self selector:@selector(frame:)];
        [clockLink addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
    }
    return self;
}
- (void)pause:(BOOL)paused {
    last=0;
    clockLink.paused=paused;
    if(paused) buttonTouch=nil;
    [audio pause:paused];
}
- (void)frame:(CADisplayLink *)link {
    int best=game.best,previous=game.score;
    Phase phase=game.phase;
    if(last) {
        double dt=link.timestamp-last;
        now+=dt;
        if(title) {
            if(advanceTitle(&game,dt)) { trail.pulse=false; [audio flap]; }
        } else advance(&game,dt);
        stepTrail(&trail,&game,now,dt);
        [audio splash:unit(1-10*(now-trail.soundHit))];
    }
    last=link.timestamp;
    if(game.best>best) saveBest([NSUserDefaults standardUserDefaults],game.best);
    if(previous!=game.score) {
        [audio point];
        score.text=[NSString stringWithFormat:@"%d",skyValue(&game)];
        point=now;
    }
    if(phase==Flying && game.phase==Dying) [audio hitGround:game.y==GROUND];
    if(phase!=Over && game.phase==Over) {
        [audio gameplay:NO];
        [self showMenu];
    }
    // Reuse the simulation clock so a pause also freezes the fade.
    if((game.phase==Dying && phase==Flying) || (phase==Dying && !flash.hidden)) {
        float alpha=deathAlpha(&game);
        if(alpha>0) {
            flash.alpha=alpha;
            if(phase==Flying) flash.hidden=NO;
        } else flash.hidden=YES;
    }
    [self render];
}
- (void)touchesBegan:(NSSet *)touches withEvent:(UIEvent *)event {
    if(title || game.phase==Over) {
        if(!CGRectContainsPoint(play.bounds,[[touches anyObject] locationInView:play])) return;
        buttonTouch=[touches anyObject];
        [audio buttonDown:YES];
        title=NO;
        [self restart];
    } else if(game.phase==Ready) {
        takeoff=now;
        if(flap(&game)) { trail.pulse=false; [audio flap]; }
    } else if(flap(&game)) { trail.pulse=false; [audio flap]; }
}
- (void)touchesEnded:(NSSet *)touches withEvent:(UIEvent *)event {
    if(buttonTouch && [touches containsObject:buttonTouch]) {
        buttonTouch=nil;
        [audio buttonDown:NO];
    }
}
- (void)touchesCancelled:(NSSet *)touches withEvent:(UIEvent *)event {
    buttonTouch=nil;
}
- (void)dealloc {
    [audio release];
    for(int i=0;i<4;i++) [variants[i] release];
    [super dealloc];
}
@end

@interface Delegate : UIResponder <UIApplicationDelegate>
@property(nonatomic,retain) UIWindow *window;
@end
@implementation Delegate
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options {
    self.window=[[[UIWindow alloc] initWithFrame:[UIScreen mainScreen].bounds] autorelease];
    UIViewController *vc=[[[UIViewController alloc] init] autorelease];
    vc.view=[[[PlayView alloc] initWithFrame:self.window.bounds] autorelease];
    self.window.rootViewController=vc;
    [self.window makeKeyAndVisible];
    return YES;
}
- (void)applicationWillResignActive:(UIApplication *)app {
    [(PlayView *)self.window.rootViewController.view pause:YES];
}
- (void)applicationDidBecomeActive:(UIApplication *)app {
    [(PlayView *)self.window.rootViewController.view pause:NO];
}
@end

int main(int argc,char **argv) {
    @autoreleasepool { return UIApplicationMain(argc,argv,nil,@"Delegate"); }
}
