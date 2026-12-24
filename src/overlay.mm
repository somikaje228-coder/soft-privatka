#import "ui.h"
#include "esp.h"
#include "il2cpp.h"
#include "offsets.h"
#include "memory.h"

static bool g_menuVisible = false;
static int  g_menuX = 20, g_menuY = 60, g_menuW = 280, g_menuH = 320;

@implementation OverlayWindow

- (UIView*)hitTest:(CGPoint)point withEvent:(UIEvent*)event {
    if (g_menuVisible) {
        CGRect r = CGRectMake(g_menuX, g_menuY, g_menuW, g_menuH);
        if (CGRectContainsPoint(r, point)) return [super hitTest:point withEvent:event];
        return nil;
    }
    if (event.allTouches.count < 3) return nil;
    return [super hitTest:point withEvent:event];
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    if (event.allTouches.count >= 3) {
        g_menuVisible = !g_menuVisible;
        [self setNeedsDisplay];
    }
}

@end

@implementation OverlayView

- (void)drawRect:(CGRect)rect {
    CGContextRef ctx = UIGraphicsGetCurrentContext();
    int w = rect.size.width;
    int h = rect.size.height;

    auto mgrClass = il2cpp::find_class("", "PlayerManager");
    if (mgrClass) {
        auto mgr = il2cpp::get_static_instance(mgrClass);
        if (mgr) {
            auto getControllers = il2cpp::find_method(mgrClass, "get_Controllers", 0);
            if (getControllers) {
                auto list = il2cpp::invoke(getControllers, mgr, nullptr);
                if (list) {
                    auto items = mem::readPtr((uintptr_t)list + 0x10);
                    auto size  = mem::read<int>((uintptr_t)list + 0x18);
                    if (items && size > 0 && size <= 128) {
                        auto ptrs = mem::readPtr((uintptr_t)items + 0x10);
                        uintptr_t localCam = 0;
                        for (int i = 0; i < size; i++) {
                            auto pc = mem::readPtr((uintptr_t)ptrs + i * 8);
                            if (!pc) continue;
                            auto player = (uintptr_t)mem::readPtr((uintptr_t)pc + off::PC_Player);
                            if (!player) continue;
                            bool isLocal = mem::read<uint8_t>(player + off::PL_IsLocal) != 0;
                            if (isLocal) {
                                localCam = (uintptr_t)mem::readPtr((uintptr_t)pc + off::PC_MainCamera);
                                break;
                            }
                        }
                        if (localCam) {
                            auto viewMat = (const float*)mem::readPtr(localCam + off::CAM_ViewMatrix);
                            auto projMat = (const float*)mem::readPtr(localCam + off::CAM_ProjMatrix);
                            if (viewMat && projMat) {
                                auto players = esp::collect();
                                esp::render(ctx, w, h, players, viewMat, projMat);
                            }
                        }
                    }
                }
            }
        }
    }

    shield::tick();
    chams::tick();

    if (!g_menuVisible) return;

    CGContextSetFillColorWithColor(ctx, [UIColor colorWithRed:0.08 green:0.08 blue:0.08 alpha:0.95].CGColor);
    CGContextFillRect(ctx, CGRectMake(g_menuX, g_menuY, g_menuW, g_menuH));
    CGContextSetStrokeColorWithColor(ctx, [UIColor colorWithRed:0.4 green:0.4 blue:0.5 alpha:1].CGColor);
    CGContextSetLineWidth(ctx, 1.5);
    CGContextStrokeRect(ctx, CGRectMake(g_menuX, g_menuY, g_menuW, g_menuH));

    UIFont* font = [UIFont systemFontOfSize:15 weight:UIFontWeightMedium];
    UIColor* white = [UIColor whiteColor];
    UIColor* green = [UIColor colorWithRed:0.3 green:1 blue:0.4 alpha:1];
    UIColor* grey  = [UIColor colorWithRed:0.6 green:0.6 blue:0.6 alpha:1];

    float x = g_menuX + 20;
    float y = g_menuY + 20;
    [@"LegendaMod" drawAtPoint:CGPointMake(x, y) withAttributes:@{NSFontAttributeName:font, NSForegroundColorAttributeName:white}];
    y += 40;

    auto drawBtn = ^(NSString* label, bool state, float yy) {
        UIColor* col = state ? green : grey;
        NSString* text = [NSString stringWithFormat:@"%@  [%@]", label, state ? @"ON" : @"OFF"];
        [text drawAtPoint:CGPointMake(x, yy) withAttributes:@{NSFontAttributeName:font, NSForegroundColorAttributeName:col}];
    };

    drawBtn(@"ESP",          esp::enabled,    y); y += 36;
    drawBtn(@"Chams (XRay)", chams::enabled,  y); y += 36;
    drawBtn(@"Shield",       shield::enabled, y); y += 36;
    drawBtn(@"Box",          esp::drawBox,    y); y += 36;
    drawBtn(@"Line",         esp::drawLine,   y); y += 36;
    drawBtn(@"HP Bar",       esp::drawHp,     y); y += 36;
    drawBtn(@"Name",         esp::drawName,   y); y += 36;
    drawBtn(@"Distance",     esp::drawDist,   y); y += 36;
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    if (!g_menuVisible) return;
    UITouch* t = touches.anyObject;
    CGPoint p = [t locationInView:self];
    float x = g_menuX + 20;
    float y = g_menuY + 60;

    struct { float y; bool* ptr; } items[] = {
        { y + 0*36, &esp::enabled },
        { y + 1*36, &chams::enabled },
        { y + 2*36, &shield::enabled },
        { y + 3*36, &esp::drawBox },
        { y + 4*36, &esp::drawLine },
        { y + 5*36, &esp::drawHp },
        { y + 6*36, &esp::drawName },
        { y + 7*36, &esp::drawDist },
    };
    for (auto& it : items) {
        if (p.y >= it.y && p.y < it.y + 36 && p.x >= x && p.x < g_menuX + g_menuW - 20) {
            *it.ptr = !*it.ptr;
            [self setNeedsDisplay];
            break;
        }
    }
}

@end
