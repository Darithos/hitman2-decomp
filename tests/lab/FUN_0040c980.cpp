// Differential test: FUN_0040c980 (0x0040C980, plain RET, __thiscall) against the original. The base initialiser 0x0040C8F0 (__thiscall, no stack argument, result not used: EAX is zeroed
// right after) is mocked; the IAT slot 0x0063B26C (USER32!RegisterWindowMessageA, __stdcall one argument) is patched with a logging mock that returns a random value (limit: the real API never
// runs; the test checks the slot, the argument = the ADDRESS 0x00683470 and that the result lands in [this+4]). Global 0x006A8C5C is declared (written). EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040c980.cpp"

namespace {
uint32_t __stdcall F40C980_MockRegMsg(const void* s) { lab::rec(0x0063B26Cu, nullptr, s); return lab::ret32(); }
struct F40C980_IatPatch {
    uintptr_t slot; uint32_t old;
    F40C980_IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~F40C980_IatPatch() { memcpy((void*)slot, &old, 4); }
};
}

LAB_TEST(0x0040C980, 68, FUN_0040c980) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0040C980;
    lab::CallMocks cm;
    cm.mock(0x0040C8F0, (void*)&lab::MockU32<0x0040C8F0>::fn);
    cm.sites({0x0040C983});
    if (!cm.ok()) c.fail("call mock setup failed");
    F40C980_IatPatch patch(0x0063B26C, (void*)&F40C980_MockRegMsg);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C5C, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040c980(self, nullptr); });
    }
}
