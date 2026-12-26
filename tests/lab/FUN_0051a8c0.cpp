// Differential test: FUN_0051a8c0 (0x0051A8C0) against the original code. The helper pointer at +0x1150 is null on about a quarter of the cases (xor al,al: EAX = entry EAX & 0xFFFFFF00, so the
// original is entered through lab::EaxThunk with a random K that is also passed as `entryEax`). Otherwise slot 5 (+0x14, no stack argument, RET 0) of the helper is a NAKED mock that
// logs its entry EAX (must be the helper's vtable pointer) and sometimes returns it unchanged (no EAX write), sometimes writes only AL (possibly 0 into the low byte of the vtable pointer),
// sometimes returns 0, sometimes a full random EAX: the original's `neg/sbb/neg` result 0/1 depends on the whole EAX.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0051a8c0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | ((x & 1) ? 0u : ((x >> 8) & 0xFFu)); }   // only AL written (zero half of the time: r != 0 through bits 8..31)
        case 2: return 0u;                                                        // zero in all of EAX
        case 3: return lab::ret32() & 0xFFu;                                      // small value
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M5() { __asm { push ecx
                                      push eax
                                      push 5
                                      call H0
                                      add  esp, 12
                                      ret } }
} // namespace

LAB_TEST(0x0051A8C0, 25, FUN_0051a8c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0051A8C0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(5, (void*)&M5);
    alignas(16) uint8_t self[0x1200];
    alignas(16) uint8_t helper[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(helper, sizeof helper);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, helper, sizeof helper);
        lab::putp(helper, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x1150, 0);
        else lab::putp(self, 0x1150, helper);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051a8c0(self, k); });
    }
}
