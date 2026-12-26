// Differential test: FUN_00419ef0 (0x00419EF0, __thiscall(this, a, b), RET 8) against the original. this is a 0x1950-byte block with a MockVT; the seed
// [this+0x1948] is random (and 0 / 0xFFFFFFFF / sign-bit values now and then). this->vf94 (+0x178, RET 0x14: five dwords) is a __thiscall mock that logs ECX,
// the dword behind its first argument (the drawn number: the pointer itself is a stack address that differs between the runs), and the other four arguments,
// then overwrites that dword with a random value (so a body that re-reads the local instead of keeping the drawn number fails) and returns a random EAX
// (ignored by the original). EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_00419ef0.cpp"

namespace {
uint32_t __fastcall t419ef0_V94(void* self, void*, uint32_t* pv, uint32_t n, uint32_t k, uint32_t a, uint32_t b) {
    lab::rec(94, self, *pv, n, k, a, b);
    *pv = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00419EF0, 69, FUN_00419ef0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00419EF0;
    lab::MockVT vt;
    vt.set(94, (void*)&t419ef0_V94);
    alignas(16) static uint8_t self[0x1950];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t seeds[] = {0u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 1u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self + 0x1940, 0x10);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x1948, seeds[c.rng.below(5)]);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), junkEdx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (void*)(uintptr_t)junkEdx, a, b); },
                  [&] { return h2::impl::FUN_00419ef0(self, (void*)(uintptr_t)junkEdx, a, b); });
    }
}
