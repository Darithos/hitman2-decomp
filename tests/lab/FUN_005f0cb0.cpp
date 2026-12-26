// Differential test: FUN_005f0cb0 (0x005F0CB0) against the original code.
// Mock objects: listA, listB and the sub-object at p+0x19 share one mock vtable: slot 18 (Begin, pops 1: &it) fills the 12-byte iterator
// with scripted bytes; slot 20 (Next, pops 1: &it) returns a scripted value and writes the iterator's dword 0 (zero a quarter of the time:
// the loop's only exit, rule (z)); slot 5 (no args) returns 0 a quarter of the time, else a small count. this gets a second mock vtable for
// slots 86, 87 (pops 1) and 89. The iterator pointer is a frame address (different in the two runs), so the mocks log the receiver only.
// Paths: listA / listB null or not, p (this+0x4A00) null or not, slot 5 zero or not, every loop with 0 and with several rounds.
#include "lab.h"
#include "../../src/engine/FUN_005f0cb0.cpp"

namespace {
uint32_t __fastcall FUN_005f0cb0_MBegin(void* self, void*, void* it) {
    lab::rec(18u, self);
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall FUN_005f0cb0_MNext(void* self, void*, void* it) {
    lab::rec(20u, self);
    const uint32_t r = lab::ret32();
    lab::put32(it, 0, (r & 3) ? (r | 1u) : 0u);
    return lab::ret32();
}
uint32_t __fastcall FUN_005f0cb0_MCount(void* self, void*) {
    lab::rec(5u, self);
    const uint32_t r = lab::ret32();
    return (r & 3) ? ((r >> 8) & 0x1Fu) | 1u : 0u;
}
} // namespace

LAB_TEST(0x005F0CB0, 423, FUN_005f0cb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*, void*);
    const Fn original = (Fn)0x005F0CB0;
    static uint8_t self[0x4A10];
    static uint8_t buf[0x1000];
    alignas(16) uint8_t listA[0x20];
    alignas(16) uint8_t listB[0x20];
    alignas(16) uint8_t p[0x40];
    lab::MockVT lvt;
    lvt.set(18, (void*)&FUN_005f0cb0_MBegin);
    lvt.set(20, (void*)&FUN_005f0cb0_MNext);
    lvt.set(5, (void*)&FUN_005f0cb0_MCount);
    lab::MockVT svt;
    svt.set(86, (void*)&lab::MockU32<86>::fn);
    svt.set(87, (void*)&lab::MockU32<87, uint32_t>::fn);
    svt.set(89, (void*)&lab::MockU32<89>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    sc.add(listA, sizeof listA);
    sc.add(listB, sizeof listB);
    sc.add(p, sizeof p);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, listA, sizeof listA);
        lab::fill(c.rng, listB, sizeof listB);
        lab::fill(c.rng, p, sizeof p);
        const uint32_t sel = c.rng.u32();
        lab::putp(self, 0, svt.slot);
        lab::putp(self, 0x48AB, buf + 4 * (sel >> 8 & 7));
        lab::putp(self, 0x4A00, (sel & 4) ? nullptr : (void*)p);
        lab::putp(listA, 0, lvt.slot);
        lab::putp(listB, 0, lvt.slot);
        lab::putp(p, 0x19, lvt.slot);
        void* a = (sel & 1) ? nullptr : (void*)listA;
        void* b = (sel & 2) ? nullptr : (void*)listB;
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, b, a); },
                  [&] { return h2::impl::FUN_005f0cb0(self, nullptr, a1, b, a); });
    }
}
