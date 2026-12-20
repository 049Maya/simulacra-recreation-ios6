#import <Foundation/Foundation.h>
@interface Soundtrack : NSObject
- (void)gameplay:(BOOL)playing;
- (void)hitGround:(BOOL)ground;
- (void)flap;
- (void)point;
- (void)buttonDown:(BOOL)down;
- (void)splash:(float)gain;
- (void)pause:(BOOL)paused;
@end
