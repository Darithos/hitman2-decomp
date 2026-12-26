// Differential test: ZActor_vf338 (0x00464900) against the original code, with mocks that fill and log the two stack buffers.
#include "lab.h"
#include "../../src/player/ZActor_vf338.cpp"

namespace {
// the two buffers live on the caller's stack: a is a 12-byte vector, b a 36-byte 3x3 matrix (the real ZActor::vf33 copies all nine dwords - the first version
// of this test wrote only 3 and missed an undersized b in the reimplementation). Slot 33 fills both, slots 362 / 32 log what they see (and slot 32 sometimes rewrites a[1]).
void __fastcall Slot33(void* self, void*, uint32_t* b, uint32_t* a) {
    lab::rec(33, self);
    for (int k = 0; k < 3; ++k) a[k] = lab::ret32();
    for (int k = 0; k < 9; ++k) b[k] = lab::ret32();
}
void __fastcall Slot362(void* self, void*, uint32_t* a, uint32_t one) { lab::rec(362, self, a[0], a[1], a[2], one); a[1] = lab::ret32(); }
void __fastcall Slot32(void* self, void*, uint32_t* b, uint32_t* a) {
    lab::rec(32, self, b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], b[8], a[0], a[1], a[2]);
    if (lab::ret32() & 1) a[1] = lab::ret32();
}
} // namespace

LAB_TEST(0x00464900, 116, ZActor_vf338) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX: the vf193 result on the early exit, else a[1] (compared in full)
    const Fn original = (Fn)0x00464900;
    lab::MockVT vt;
    vt.set(193, (void*)&lab::MockU32<193, uint32_t>::fn);          // its result reaches EAX on the early exit: scripted full 32-bit value
    vt.set(33, (void*)&Slot33);
    vt.set(362, (void*)&Slot362);
    vt.set(32, (void*)&Slot32);
    alignas(16) uint8_t self[0x680];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x574, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf338(self, nullptr); });
    }
}
