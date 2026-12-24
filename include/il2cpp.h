#pragma once
#include <dlfcn.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

typedef void* Il2CppObject;
typedef void* Il2CppClass;
typedef void* MethodInfo;
typedef void* Il2CppDomain;
typedef void* Il2CppAssembly;
typedef void* Il2CppImage;
typedef void* Il2CppField;

struct Il2CppString {
    Il2CppObject object;
    int32_t length;
    char16_t chars[1];
};

namespace il2cpp {
    extern void* (*domain_get)();
    extern Il2CppClass* (*class_from_name)(Il2CppImage*, const char*, const char*);
    extern Il2CppImage* (*class_get_image)(Il2CppClass*);
    extern MethodInfo* (*class_get_method_from_name)(Il2CppClass*, const char*, int);
    extern Il2CppObject* (*runtime_invoke)(MethodInfo*, void*, void**, void**);
    extern Il2CppClass* (*object_get_class)(Il2CppObject*);
    extern const char* (*object_get_class_name)(Il2CppObject*);
    extern const char* (*method_get_name)(MethodInfo*);
    extern void* (*field_get_value)(Il2CppObject*, Il2CppField*);
    extern void (*field_set_value)(Il2CppObject*, Il2CppField*, void*);
    extern Il2CppObject* (*object_new)(Il2CppClass*);
    extern Il2CppObject* (*string_new)(const char*);
    extern Il2CppImage* (*assembly_get_image)(Il2CppAssembly*);
    extern Il2CppAssembly* (*domain_assembly_open)(Il2CppDomain*, const char*);
    extern size_t (*domain_get_assemblies)(Il2CppDomain*, Il2CppAssembly**);
    extern void* (*class_get_static_field_data)(Il2CppClass*);
    extern Il2CppClass* (*class_get_parent)(Il2CppClass*);
    extern Il2CppField* (*class_get_field_from_name)(Il2CppClass*, const char*);

    void init();
    Il2CppClass* find_class(const char* ns, const char* name);
    MethodInfo* find_method(Il2CppClass*, const char* name, int argc);
    Il2CppObject* invoke(MethodInfo*, Il2CppObject* obj, void** args);
    Il2CppObject* get_static_instance(Il2CppClass*);
}
