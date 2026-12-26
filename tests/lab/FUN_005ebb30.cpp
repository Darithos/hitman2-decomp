// Differential test: FUN_005ebb30 (0x005EBB30) against the original code (__thiscall, no argument, plain RET): if the global 0x006CB060 is zero call 0x005EE950(this); EAX = (that EAX or the global,
// & 0xFFFFFF00) | 1. 0x005EE950 (direct call at 0x005EBB39, __thiscall, no argument, plain RET read from its asm) is a NAKED EAX pass-through mock: it logs ECX and its entry EAX (= 0 in the original,
// the zero just tested) and returns the entry EAX unchanged / with only AL replaced / random. The global is zero a third of the time. Full EAX compared; the global is declared (read only).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ebb30.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl HEE(void* self, uint32_t eaxIn) { lab::rec(0x005EE950, self, eaxIn); return Leak(eaxIn); }
__declspec(naked) void M5EE950() {                              // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call HEE
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005EBB30, 17, FUN_005ebb30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EBB30;
    lab::CallMocks cm;
    cm.mock(0x005EE950, (void*)&M5EE950);
    cm.sites({0x005EBB39});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006CB060, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (c.rng.below(3) == 0) sc.setG<uint32_t>(0x006CB060, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ebb30(self, nullptr); });
    }
}
