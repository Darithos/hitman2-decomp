// Differential test: FUN_005947a0 (0x005947A0, __thiscall, no stack argument, plain RET) against the original code. The wheel update 0x005980C0 (__thiscall, one stack argument = [this+0x98],
// RET 4; sites 0x005947CD, 0x0059480A) is mocked by a custom mock that logs ECX and the argument and WRITES the record's flag byte (element + 0x10) with a scripted value (0 about a third of
// the time): the original reads that byte after the call, so a flag read before the call would differ. Wheel counts [this+0x88] / [this+0x8C] take -2..4 (zero and negative skip). EAX = the
// last read of [this+0x8C], compared in full; post-state: the whole object (the stored 1.0f / 0 in this+0x80 and the flag bytes).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005947a0.cpp"

namespace {
uint32_t __fastcall t47a0_M5980C0(void* self, void*, uint32_t a) {
    lab::rec(0x005980C0, self, a);
    const uint32_t r = lab::ret32();
    static_cast<uint8_t*>(self)[0x10] = (r % 3 == 0) ? 0 : static_cast<uint8_t>(r >> 8) | 1;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005947A0, 144, FUN_005947a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005947A0;
    lab::CallMocks cm;
    cm.mock(0x005980C0, (void*)&t47a0_M5980C0);
    cm.sites({0x005947CD, 0x0059480A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x88, (uint32_t)((int32_t)c.rng.below(7) - 2));
        lab::put32(self, 0x8C, (uint32_t)((int32_t)c.rng.below(7) - 2));
        if (c.rng.below(16) == 0) lab::put32(self, 0x8C, 0x80000000u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005947a0(self, nullptr); });
    }
}
