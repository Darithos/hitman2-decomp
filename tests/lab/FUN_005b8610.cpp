// Differential test: FUN_005b8610 (0x005B8610, __thiscall, RET 4, one object argument) against the original code. this.vf11() (0x2C, no args) returns the count (0 driven, small otherwise),
// this.vf16(i) (0x40, one arg), this.vf15(i) (0x3C, one arg: the receiver class's slot 15 is RET 4) and a1.vf7(r2, r1) (0x1C of the argument object, two args) are mocked in two MockVTs and log their arguments. EAX = the count.
#include "lab.h"
#include "../../src/engine/FUN_005b8610.cpp"

namespace {
uint32_t gCount = 0;
uint32_t __fastcall M11(void* self, void*) { lab::rec(11, self); return gCount; }
}

LAB_TEST(0x005B8610, 74, FUN_005b8610) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B8610;
    lab::MockVT vt, vtA;
    vt.set(11, (void*)&M11);
    vt.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    vt.set(15, (void*)&lab::MockU32<15, uint32_t>::fn);
    vtA.set(7, (void*)&lab::MockU32<7, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vt.slot);
        lab::putp(obj, 0, vtA.slot);
        gCount = (i % 6 == 0) ? 0u : 1u + c.rng.below(6);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::FUN_005b8610(self, nullptr, obj); });
    }
}
