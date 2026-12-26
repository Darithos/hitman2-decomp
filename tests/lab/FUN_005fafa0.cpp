// Differential test: FUN_005fafa0 (0x005FAFA0, __thiscall, no stack argument, plain RET) against the original code. Ring of up to 4 records (stride 0x5B) at this, index at +8, count at +0x17D.
// The check 0x005FAD50 (call at 005FAFF8, thiscall, RET 0) is mocked by a NAKED pass-through: it returns the entry EAX unchanged, only AL replaced, or a scripted value with AL = 0 / != 0,
// and logs its entry EAX, so the missing preload shows up. Count: <= 0 (early exit), 1..4. Index: 0..n-1 (the wrap and the negative `dec` path are reached with idx = n-1 / 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005fafa0.cpp"

namespace {
uint32_t __cdecl Fa0H(uint32_t eaxIn, void* self) {
    lab::rec(0x005FAD50, self, eaxIn);
    const uint32_t x = lab::ret32();
    switch (x % 4) {
        case 0: return eaxIn;                                          // EAX untouched (AL = low byte of the record pointer)
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); // only AL written
        case 2: return lab::ret32() & 0xFFFFFF00u;                     // AL = 0, random upper bits
        default: return lab::ret32() | 1u;                             // AL != 0 half the time
    }
}
__declspec(naked) void Fa0M() { __asm { push ecx
                                        push eax
                                        call Fa0H
                                        add  esp, 8
                                        ret } }
} // namespace

LAB_TEST(0x005FAFA0, 148, FUN_005fafa0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FAFA0;
    alignas(16) uint8_t self[0x1D0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    lab::CallMocks cm;
    cm.mock(0x005FAD50, (void*)&Fa0M);
    cm.sites({0x005FAFF8});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t sel = c.rng.below(8);
        const int32_t n = sel == 0 ? 0 : sel == 1 ? -1 - (int32_t)c.rng.below(3) : 1 + (int32_t)c.rng.below(4);
        lab::put32(self, 0x17D, (uint32_t)n);
        const uint32_t lim = n > 0 ? (uint32_t)n : 1u;
        uint32_t idx = c.rng.below(lim);
        if (c.rng.below(3) == 0) idx = lim - 1;
        if (c.rng.below(6) == 0) idx = 0;
        lab::put32(self, 8, idx);
        for (uint32_t r = 0; r < 4; ++r) {                             // flags of the records: mostly set, sometimes clear
            uint8_t* rec = self + r * 0x5B;
            if (c.rng.below(4) == 0) rec[0x58] = 0; else rec[0x58] = 1 + (uint8_t)c.rng.below(200);
            if (c.rng.below(4) == 0) rec[0x20] = 0;
            if (c.rng.below(3) == 0) rec[0x5A] = 0;
        }
        lab::put32(self, 0x17D, (uint32_t)n);                          // the record bytes above do not overlap +0x17D (record 3 ends at 0x16C), re-stated for clarity
        lab::put32(self, 8, idx);
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self); }, [&] { return h2::impl::FUN_005fafa0(self, nullptr); });
    }
}
