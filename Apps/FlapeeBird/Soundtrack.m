#import <AVFoundation/AVFoundation.h>
#import "Soundtrack.h"
#import <dispatch/dispatch.h>

#include "AudioSelection.h"
@implementation Soundtrack {
    AVAudioPlayer *voices[16], *music;
    unsigned flaps,pipes,grounds;
    // Main thread submits events. Each player has one serial owner after init.
    dispatch_queue_t themes, water, effects;
    float requestedGain; // main thread only
    BOOL wet; // water queue only
}
- (id)init {
    if((self=[super init])) {
        themes=dispatch_queue_create("local.flapee.themes", DISPATCH_QUEUE_SERIAL);
        water=dispatch_queue_create("local.flapee.water", DISPATCH_QUEUE_SERIAL);
        effects=dispatch_queue_create("local.flapee.effects", DISPATCH_QUEUE_SERIAL);
        [[AVAudioSession sharedInstance] setCategory:AVAudioSessionCategoryAmbient error:NULL];
        NSArray *names=@[@"theme",@"theme-muted",@"piss",@"button-pressed",@"button-released",
                         @"point",@"flap1",@"flap2",@"flap3",@"hit-pipe1",@"hit-pipe2",
                         @"hit-ground1",@"hit-ground2",@"flap1",@"flap2",@"flap3"];
        for(int i=0;i<16;i++) {
            NSURL *url=[[NSBundle mainBundle] URLForResource:names[i] withExtension:@"wav"];
            if(!url) continue;
            AVAudioPlayer *v=voices[i]=[[AVAudioPlayer alloc] initWithContentsOfURL:url error:NULL];
            if(i<3) v.numberOfLoops=-1;
            else v.enableRate=YES;
            if(i==1) v.volume=.5f;
            if(![v prepareToPlay]) NSLog(@"Cannot prepare %@",url);
        }
    }
    return self;
}
- (void)play:(int)i {
    AVAudioPlayer *v=voices[i];
    v.currentTime=0;
    v.rate=1.f+.2f*arc4random_uniform(65536)/65536.f;
    [v play];
}
- (void)flap {
    dispatch_async(effects, ^{
        // A bag boundary can repeat a 281 ms sample after only 150 ms.
        int i=6+pick(&flaps,3);
        [self play:voices[i].playing ? i+7 : i];
    });
}
- (void)point {
    dispatch_async(effects, ^{ [self play:5]; });
}
- (void)buttonDown:(BOOL)down {
    dispatch_async(effects, ^{ [self play:down?3:4]; });
}
- (void)hitGround:(BOOL)ground {
    dispatch_async(themes, ^{
        [music pause];
        music=nil;
    });
    dispatch_async(effects, ^{
        [self play:ground?11+pick(&grounds,2):9+pick(&pipes,2)];
    });
}
- (void)gameplay:(BOOL)playing {
    dispatch_async(themes, ^{
        [music pause];
        music=voices[playing?1:0];
        music.currentTime=0;
        [music play];
    });
    [self splash:0];
}
- (void)splash:(float)gain {
    if(gain==requestedGain) return;
    requestedGain=gain;
    dispatch_async(water, ^{
        AVAudioPlayer *v=voices[2];
        if(gain>0) {
            v.volume=gain;
            if(!wet) [v play];
        } else if(wet) {
            [v pause];
            v.currentTime=0;
        }
        wet=gain>0;
    });
}
- (void)pause:(BOOL)paused {
    // Enqueue on each owner so background/foreground cannot reorder its events.
    dispatch_async(themes, ^{
        if(paused) [music pause];
        else if(!music.playing) [music play];
    });
    dispatch_async(water, ^{
        if(paused) [voices[2] pause];
        else if(wet) [voices[2] play];
    });
    if(paused) dispatch_async(effects, ^{
        for(int i=3;i<16;i++) [voices[i] pause];
    });
}
- (void)dealloc {
    dispatch_release(themes);
    dispatch_release(water);
    dispatch_release(effects);
    for(int i=0;i<16;i++) [voices[i] release];
    [super dealloc];
}
@end
