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
        il2
