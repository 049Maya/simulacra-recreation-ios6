#import <Foundation/Foundation.h>

static NSString *const BestKey=@"flapeebird.totalScore";

static inline NSInteger loadBest(NSUserDefaults *prefs) {
    return [prefs integerForKey:BestKey];
}

static inline BOOL saveBest(NSUserDefaults *prefs, NSInteger score) {
    if (score<=loadBest(prefs)) return YES;
    [prefs setInteger:score forKey:BestKey];
    return [prefs synchronize];
}
