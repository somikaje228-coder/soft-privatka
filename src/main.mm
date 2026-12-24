#import "ui.h"
#include "il2cpp.h"
#include "esp.h"
#include <dlfcn.h>
#include <unistd.h>
#include <dispatch/dispatch.h>

static bool g_initialized = false;

static void* waitForIl2Cpp() {
    for (int i = 0; i < 300; i++) {
        auto fn = dlsym(RTLD_DEFAULT, "il2cpp_domain_get");
        if (fn) return fn;
        usleep(100000);
    }
    return nullptr;
}

__attribute__((constructor))
static void onLoad() {
    dispatch_async(dispatch_get_global_queue(0, 0), ^{
        if (!waitForIl2Cpp()) return;
        il2cpp::init();
        usleep(500000);

        dispatch_async(dispatch_get_main_queue(), ^{
            UIWindow* mainWin = UIApplication.sharedApplication.windows.firstObject;
            CGRect frame = mainWin ? mainWin.bounds : UIScreen.mainScreen.bounds;

            OverlayWindow* overlay = [[OverlayWindow alloc] initWithFrame:frame];
            overlay.windowLevel = UIWindowLevelAlert + 1;
            overlay.backgroundColor = [UIColor clearColor];
            overlay.hidden = NO;

            UIViewController* vc = [UIViewController new];
            vc.view = [[OverlayView alloc] initWithFrame:frame];
            vc.view.backgroundColor = [UIColor clearColor];
            overlay.rootViewController = vc;

            g_initialized = true;

            NSTimer* timer = [NSTimer scheduledTimerWithTimeInterval:1.0/60.0
                repeats:YES block:^(NSTimer* t) {
                if (!g_initialized) return;
                [overlay.rootViewController.view setNeedsDisplay];
            }];
            (void)timer;
        });
    });
}
