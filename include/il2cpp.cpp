#include "il2cpp.h"
#include <dlfcn.h>
#include <cstdio>

namespace il2cpp {

    #define RESOLVE(name) \
        name = (decltype(name))dlsym(RTLD_DEFAULT, #name);

    void init() {
        RESOLVE(domain_get);
        RESOLVE(class_from_name);
        RESOLVE(class_get_image);
        RESOLVE(class_get_method_from_name);
        RESOLVE(runtime_invoke);
        RESOLVE(object_get_class);
        RESOLVE(object_get_class_name);
        RESOLVE(method_get_name);
        RESOLVE(field_get_value);
        RESOLVE(field_set_value);
        RESOLVE(object_new);
        RESOLVE(string_new);
        RESOLVE(assembly_get_image);
        RESOLVE(domain_assembly_open);
        RESOLVE(domain_get_assemblies);
        RESOLVE(class_get_static_field_data);
        RESOLVE(class_get_parent);
        RESOLVE(class_get_field_from_name);
    }

    Il2CppClass* find_class(const char* ns, const char* name) {
        if (!domain_get) return nullptr;
        auto domain = domain_get();
        size_t count = 0;
        Il2CppAssembly** assemblies = (Il2CppAssembly**)domain_get_assemblies(domain, &count);
        if (!assemblies) return nullptr;
        for (size_t i = 0; i < count; i++) {
            auto img = assembly_get_image(assemblies[i]);
            if (!img) continue;
            auto cls = class_from_name(img, ns, name);
            if (cls) return cls;
        }
        return nullptr;
    }

    MethodInfo* find_method(Il2CppClass* cls, const char* name, int argc) {
        if (!cls) return nullptr;
        return class_get_method_from_name(cls, name, argc);
    }

    Il2CppObject* invoke(MethodInfo* mi, Il2CppObject* obj, void** args) {
        if (!mi) return nullptr;
        return runtime_invoke(mi, obj, args, nullptr);
    }

    Il2CppObject* get_static_instance(Il2CppClass* cls) {
        if (!cls) return nullptr;
        auto mi = find_method(cls, "get_Instance", 0);
        if (mi) return invoke(mi, nullptr, nullptr);
        return nullptr;
    }
}
