// Differential test: FUN_0051c770 (0x0051C770) against the original code. Slot 311 (+0x4DC, no stack argument, RET 0) of `this` is a NAKED mock that logs its entry EAX (must be the vtable
// pointer) and sometimes returns it unchanged, sometimes writes only AL (also 0 into the low byte), sometimes returns 0, sometimes a full random EAX. The byte at +0x1170 is zero about
// half of the time. The original's EAX = (r & 0xFFFFFF00) | (r != 0 && b != 0) is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_0051c770.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return 0u;
        case 3: return lab::ret32() & 0xFFu;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M311() { __asm { push ecx
                                        push eax
                                        push 311
                                        call H0
                                        add  esp, 12
                                        ret } }
} // namespace

LAB_TEST(0x0051C770, 33, FUN_0051c770) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051C770;
    lab::MockVT vt;
    vt.set(311, (void*)&M311);
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(2) == 0) self[0x1170] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051c770(self, nullptr); });
    }
}
