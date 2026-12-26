// Differential test: ConstrainedParticleSystem::InitOkX (0x004DF450) against the original code. EAX is compared in full: the count (<= 0) on the early exit,
// else the pointer array + 0x34 * iterations + 0x14. The "count inside the particle array" cases make the loop change its own count, so the iteration
// count (and with it the returned pointer) depends on the count being re-read every iteration.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_InitOkX.cpp"

LAB_TEST(0x004DF450, 50, ConstrainedParticleSystem_InitOkX) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004DF450;
    alignas(16) uint8_t self[0x40], parts[0x34 * 8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::putp(self, 0x0F, parts);
        void* obj = self;
        if (c.rng.below(4) == 0) {                                 // the count field (obj+0x28) is dword 0 of record m: iteration m overwrites it
            const uint32_t m = 1 + c.rng.below(4);                 // with rec_m[0x0C] (= n2, -2 .. 7), and the next loop test uses the new value
            obj = (void*)((uintptr_t)parts + 0x34 * m - 0x28);
            lab::putp(obj, 0x0F, parts);                           // this field lies in record m-1 (+0x1B), which the loop never writes
            lab::put32(obj, 0x28, m + 1 + c.rng.below(3));         // initial count > m, so the loop reaches record m
            lab::put32(parts, 0x34 * m + 0x0C, (uint32_t)((int32_t)c.rng.below(10) - 2));
        } else {
            int32_t n = (int32_t)c.rng.below(8);                   // 0 .. 7 particles
            if (c.rng.below(8) == 0) n = -(int32_t)c.rng.below(3);  // zero / negative: signed compare
            if (c.rng.below(16) == 0) n = (int32_t)(0x80000000u + c.rng.below(2));   // INT_MIN, INT_MIN+1: signed (JLE), not unsigned
            lab::put32(self, 0x28, (uint32_t)n);
        }
        lab::Both(c, sc, 0, [&] { return original(obj); }, [&] { return h2::impl::ConstrainedParticleSystem_InitOkX(obj, nullptr); });
    }
}
