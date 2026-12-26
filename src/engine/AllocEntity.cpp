// AllocEntity -- 0x0043EE00 (Ghidra: FUN_0043ee00, tracking name to be set: AllocEntity)
//
//   void* __cdecl AllocEntity(uint32_t size);      // called by every <Class>_create with sizeof(Class)
//
// Original, from the disassembly:
//     MOV EAX,[g_pSysInterface]            ; 0x006A8C64
//     MOV ECX,[EAX+0x98]                   ; memory-system object
//     MOV ECX,[ECX+0x04]                   ; allocator object (first dword = its vtable)
//     MOV EDX,[ECX]  ; PUSH 0 ; PUSH size ; CALL [EDX+0x10]        ; thiscall, vtable slot 4: Alloc(size, 0)
//     TEST ESI,ESI ; JNZ done
//     MOV EAX,[g_pInt3Handler]             ; 0x006A8C88
//     TEST EAX,EAX ; JZ int3 ; CALL EAX ; ret 0     / int3: INT3, then falls through returning 0
//
// This rewrite keeps exactly those semantics and additionally records every allocation size so we can compare the
// live distribution with the class sizes decoded into data/classes.json (see tools/check_alloc_stats.py).
#include <windows.h>
#include <cstdio>
#include <map>
#include <mutex>
#include "h2/hero.h"
#include "h2/hook.h"

namespace {

constexpr uintptr_t kSysInterface = 0x006A8C64;   // ZSysInterface* g_pSysInterface
constexpr uintptr_t kInt3Handler  = 0x006A8C88;   // void (*g_pInt3Handler)()

using AllocFn      = void*(__thiscall*)(void* self, uint32_t size, uint32_t flags);
using Int3Handler  = void (*)();

void* (__cdecl* AllocEntity_orig)(uint32_t) = nullptr;   // trampoline to the untouched original (unused unless debugging)

std::mutex                  g_statsLock;
std::map<uint32_t, uint32_t> g_bySize;                   // size -> number of allocations
uint32_t                    g_total = 0, g_failed = 0;

void WriteStats() {
    std::lock_guard<std::mutex> lock(g_statsLock);
    FILE* f = nullptr;
    if (fopen_s(&f, "h2re_alloc.txt", "w") != 0 || !f) return;
    fprintf(f, "# entity allocations seen by AllocEntity: total=%u failed=%u distinct_sizes=%zu\n",
            g_total, g_failed, g_bySize.size());
    fprintf(f, "# size_hex count\n");
    for (const auto& kv : g_bySize) fprintf(f, "%X %u\n", kv.first, kv.second);
    fclose(f);
}

void Record(uint32_t size, void* result) {
    bool dump = false;
    {
        std::lock_guard<std::mutex> lock(g_statsLock);
        ++g_total;
        ++g_bySize[size];
        if (!result) ++g_failed;
        dump = (g_total % 2000) == 0;
    }
    if (g_total <= 40) h2::Log("AllocEntity(size=0x%X) -> %p", size, result);
    if (dump) WriteStats();
}

void* __cdecl AllocEntity_hook(uint32_t size) {
    uint8_t* sys       = *reinterpret_cast<uint8_t**>(kSysInterface);
    uint8_t* memSystem = *reinterpret_cast<uint8_t**>(sys + 0x98);
    void*    allocator = *reinterpret_cast<void**>(memSystem + 4);
    void**   vtable    = *reinterpret_cast<void***>(allocator);
    void*    mem       = reinterpret_cast<AllocFn>(vtable[4])(allocator, size, 0);

    Record(size, mem);
    if (size == h2::kHeroSize && mem) h2::g_hero.store(mem);        // ZHITMAN2: remember the hero object (src/player/)
    if (!mem) {
        Int3Handler handler = *reinterpret_cast<Int3Handler*>(kInt3Handler);
        if (handler) { handler(); return nullptr; }
        __debugbreak();                                   // the original executes INT3 here, then returns 0
    }
    return mem;
}

// First bytes of the original at 0x0043EE00: MOV EAX,[0x006A8C64] ; MOV ECX,[EAX+0x98] ; MOV ECX,[ECX+4]
const uint8_t kExpected[] = {0xA1, 0x64, 0x8C, 0x6A, 0x00, 0x8B, 0x88, 0x98, 0x00, 0x00, 0x00, 0x8B, 0x49, 0x04};

struct Init {
    Init() { h2::AtShutdown(WriteStats); }
} g_init;

} // namespace

H2_REGISTER_HOOK_CHECKED(0x0043EE00, AllocEntity, AllocEntity_hook, &AllocEntity_orig, kExpected);
