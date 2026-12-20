#import "Best.h"
#include <assert.h>
int main(int argc, char **argv) {
    @autoreleasepool {
        NSString *suite=[NSString stringWithUTF8String:argv[1]];
        NSUserDefaults *prefs=[[NSUserDefaults alloc] initWithSuiteName:suite];
        if (argc==2) {
            assert(loadBest(prefs)==0);
            assert(saveBest(prefs,24));
        } else {
            assert(loadBest(prefs)==24);
            assert(saveBest(prefs,8));
            assert(loadBest(prefs)==24);
            [prefs removePersistentDomainForName:suite];
            puts("PASS isolated NSUserDefaults write, process relaunch and lower score");
        }
    }
}
