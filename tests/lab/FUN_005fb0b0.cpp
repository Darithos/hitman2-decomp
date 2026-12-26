// Differential test: FUN_005fb0b0 (0x005FB0B0) against the original code: __thiscall, four stack arguments (RET 0x10: a pointer to a descriptor and three values). Stores request fields into the object and calls
// SetEvent through the IAT slot 0x0063B1CC. LIMIT: the lab maps the exe with unresolved imports, so the real API never runs: the test patches the IAT dword with a __stdcall mock that logs the handle
// (must be [this+0x286]) and returns a random EAX (ignored by the function), and restores it. EAX = a3.
#include "lab.h"
#include "../../src/engine/FUN_005fb0b0.cpp"

namespace {
uint32_t __stdcall MSetEventB0(uint32_t h) {
    lab::rec(0x0063B1CCu, nullptr, h);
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

LAB_TEST(0x005FB0B0, 76, FUN_005fb0b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005FB0B0;
    IatPatch patch(0x0063B1CC, (void*)&MSetEventB0);
    alignas(16) static uint8_t self[0x2C0];
    alignas(16) static uint8_t desc[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(desc, sizeof desc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, desc, sizeof desc);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, desc, a2, a3, a4); }, [&] { return h2::impl::FUN_005fb0b0(self, nullptr, desc, a2, a3, a4); });
    }
}
