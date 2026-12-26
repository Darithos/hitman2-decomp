// Differential test: FUN_005820d0 (0x005820D0) against the original code. __thiscall, one stack argument (RET 4); EAX = this on every path.
// Objects: `self` (+0 pointer, +4 type byte) and `other`; the pointed-to objects objA (for self+0, slot 10 mock) and objB (for other+0, slot 9 mock, scripted result stored into self+0)
// each have their own MockVT. Paths driven: other == self, self+4 == 4 or not, other+4 == 4 or not, objA == objB.
#include "lab.h"
#include "../../src/engine/FUN_005820d0.cpp"

LAB_TEST(0x005820D0, 68, FUN_005820d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005820D0;
    lab::MockVT vtA, vtB;
    vtA.set(10, (void*)&lab::MockU32<10>::fn);
    vtA.set(9, (void*)&lab::MockU32<9>::fn);
    vtB.set(10, (void*)&lab::MockU32<10>::fn);
    vtB.set(9, (void*)&lab::MockU32<9>::fn);
    alignas(16) uint8_t self[0x20], other[0x20], objA[0x20], objB[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        const uint32_t r = c.rng.u32();
        self[4] = (r & 1) ? 4 : (uint8_t)(r >> 8);
        other[4] = (r & 2) ? 4 : (uint8_t)(r >> 16);
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objB, 0, vtB.slot);
        lab::putp(self, 0, objA);
        lab::putp(other, 0, (r & 4) ? (void*)objA : (void*)objB);
        void* const arg = ((r >> 24) & 7u) == 0 ? (void*)self : (void*)other;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005820d0(self, nullptr, arg); });
    }
}
