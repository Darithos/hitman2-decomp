// Differential test: FUN_005b8980 (0x005B8980, __thiscall, no argument, plain RET) against the original code. this.vf4(0) is a mock (call [vtable+0x10], one argument, RET 4; it logs ECX and the
// argument and, depending on the scripted value, REPLACES the object pointer at this+0xC by the second object block: the original reads that pointer after the call). EAX = [[this+0xC]+4] &
// 0x3FFFFFFF in all 32 bits.
#include "lab.h"
#include "../../src/engine/FUN_005b8980.cpp"

namespace {
alignas(16) uint8_t g_objB[0x20];
void* g_self = nullptr;
uint32_t __fastcall M4(void* self, void*, uint32_t a) {
    lab::rec(4, self, a);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(g_self, 0xC, g_objB);
    return r;
}
} // namespace

LAB_TEST(0x005B8980, 23, FUN_005b8980) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B8980;
    lab::MockVT vt;
    vt.set(4, (void*)&M4);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t objA[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(g_objB, sizeof g_objB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0xC, objA);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b8980(self, nullptr); });
    }
}
