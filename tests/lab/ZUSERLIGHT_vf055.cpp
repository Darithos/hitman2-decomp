// Differential test: ZUSERLIGHT_vf055 (0x00443CE0) against the original code, for light types 0, 1, 2 and beyond; the stack vectors are logged by value.
#include "lab.h"
#include "../../src/engine/ZUSERLIGHT_vf055.cpp"

namespace {
// slots 117 / 116 get the address of the caller's local vector: logged by value
void __fastcall Slot117(void* self, void*, uint32_t a3, uint32_t a4, const uint32_t* w) { lab::rec(117, self, a3, a4, w[0], w[1], w[2]); }
uint32_t __fastcall Slot116(void* self, void*, uint32_t a3, uint32_t a4, const uint32_t* w) { lab::rec(116, self, a3, a4, w[0], w[1], w[2]); return lab::ret32(); }   // last call of the type 0 path: result reaches EAX
} // namespace

LAB_TEST(0x00443CE0, 254, ZUSERLIGHT_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);   // EAX = this->0x14 (bit 0 clear / type > 2) or the result of the last vf111 / vf116 call
    const Fn original = (Fn)0x00443CE0;
    lab::MockVT vt;
    vt.set(110, (void*)&lab::MockVoid<110, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // result not used by the original
    vt.set(112, (void*)&lab::MockVoid<112, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // result not used by the original
    vt.set(111, (void*)&lab::MockU32<111, uint32_t, uint32_t, uint32_t, uint32_t>::fn);    // last call of the type 1 / 2 path: result reaches EAX
    vt.set(115, (void*)&lab::MockVoid<115, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(117, (void*)&Slot117);
    vt.set(116, (void*)&Slot116);
    alignas(16) uint8_t self[0x40], target[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(target, sizeof target);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(target, 0, vt.slot);
        if (c.rng.below(4) != 0) lab::put32(self, 0x14, lab::get32(self, 0x14) | 1u); else lab::put32(self, 0x14, lab::get32(self, 0x14) & ~1u);
        lab::put32(self, 0x1C, c.rng.below(5));                     // 0, 1, 2 and beyond (nothing)
        lab::quietF32(self, 0x2C);                                  // the floats are copied through the x87 stack: a signalling NaN would come out quieted
        lab::quietF32(self, 0x30);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, target, a2, a3, a4); }, [&] { return h2::impl::ZUSERLIGHT_vf055(self, nullptr, target, a2, a3, a4); });
    }
}
