// Differential test: FUN_005fb560 (0x005FB560) against the original code. The sub-object at this+4 answers slot 1 (ONE stack argument, 0; NAKED mock, EAX pass-through) with a pointer r;
// the function writes [r-4+0x20] = [g_pSysInterface+0x38] unless that address IS g_pSysInterface+0x38, and returns r-4. g_pSysInterface (0x006A8C64) is read through the .rdata
// constant 0x006643D8 (= its address); it is declared as a pointer global holding the mock block `sysif`. The mock's answers: the entry EAX (the vtable pointer: the missing-preload
// case; the write then lands inside the mock vtable block, which is a compared region), sysif+0x1C (the equal path: no write), or a pointer into a scratch block.
#include "lab.h"
#include "../../src/engine/FUN_005fb560.cpp"

namespace {
alignas(16) uint8_t g_scratch[0x80];
alignas(16) uint8_t g_sysif[0x100];
uint32_t Answer(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                         // returns without writing EAX: the vtable pointer
        case 1: return (uint32_t)(uintptr_t)(g_sysif + 0x1C);                         // dst == src: nothing is stored
        default: return (uint32_t)(uintptr_t)(g_scratch + 4 + 4 * (lab::ret32() % 16));
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return Answer(eaxIn);
}
__declspec(naked) void M1() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 1
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005FB560, 36, FUN_005fb560) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FB560;
    lab::MockVT vt;
    vt.set(1, (void*)&M1);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(g_scratch, sizeof g_scratch);
    sc.add(&vt, sizeof vt);
    sc.globalPtr(0x006A8C64, g_sysif, sizeof g_sysif);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, g_scratch, sizeof g_scratch);
        lab::fill(c.rng, g_sysif, sizeof g_sysif);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 4, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fb560(self, nullptr); });
    }
}
