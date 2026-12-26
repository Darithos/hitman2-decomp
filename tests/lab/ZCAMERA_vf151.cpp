// Differential test: ZCAMERA_vf151 (0x004354E0) against the original code, with mock vtables for this and the other object (the float result of vf48 is passed on).
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf151.cpp"

LAB_TEST(0x004354E0, 165, ZCAMERA_vf151) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);       // EAX = the result of the last call (vf146)
    const Fn original = (Fn)0x004354E0;
    lab::MockVT vtThis, vtObj;
    vtThis.set(150, (void*)&lab::MockVoid<150, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // 6 arguments like the real 0x00430C30 (RET 0x18): ..., r44, r45, float bits
    vtThis.set(146, (void*)&lab::MockU32<146, const void*>::fn);     // its result is the function's EAX
    vtObj.set(48, (void*)&lab::MockF32<48>::fn);
    vtObj.set(45, (void*)&lab::MockU32<45>::fn);
    vtObj.set(44, (void*)&lab::MockU32<44>::fn);
    alignas(16) uint8_t self[0x1A0], obj[0x140];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::put32(self, 0x181, lab::specialF32(c.rng));            // compared only (signalling NaNs included), copied as raw bits
        switch (c.rng.below(3)) {                                   // equal / different / identical bit patterns
            case 0: lab::put32(self, 0x185, lab::get32(self, 0x181)); break;
            case 1: lab::put32(self, 0x185, lab::get32(self, 0x181) ^ 0x80000000u); break;       // +0 vs -0 are equal; others differ
            default: lab::put32(self, 0x185, lab::specialF32(c.rng)); break;
        }
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, unused); }, [&] { return h2::impl::ZCAMERA_vf151(self, nullptr, obj, unused); });
    }
}
