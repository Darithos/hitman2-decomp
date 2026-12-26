// Differential test: FUN_005ade30 (0x005ADE30): __thiscall, 1 stack argument (RET 4). this+8 = module handle: 0 -> return 0 without a call; else GetProcAddress(handle, name) through
// the IAT slot 0x0063B088 (__stdcall, 2 arguments).
//   LIMIT: the lab maps the exe with unresolved imports, so the real API never runs. The IAT dword is patched with a logging __stdcall mock returning a random full EAX and
//   restored afterwards: this checks the slot, the argument order (handle, name), the call and that the API's EAX is returned; not what the real GetProcAddress does.
#include "lab.h"
#include "../../src/engine/FUN_005ade30.cpp"

namespace {
uint32_t __stdcall MockApi(uint32_t h, const void* name) {
    lab::rec(0x0063B088u, nullptr, h, name);
    return lab::ret32();
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005ADE30, 25, FUN_005ade30) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005ADE30;
    IatPatch patch(0x0063B088, (void*)&MockApi);
    alignas(16) uint8_t self[0x20], name[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(name, sizeof name);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, name, sizeof name);
        if (c.rng.below(3) == 0) lab::put32(self, 8, 0);
        const void* n = c.rng.below(8) == 0 ? nullptr : name;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_005ade30(self, nullptr, n); });
    }
}
