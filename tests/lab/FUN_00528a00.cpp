// Differential test: FUN_00528a00 (0x00528A00, __thiscall(), plain RET, no calls) against the original code. this+8 = the request word (random low 7 bits in most cases, 0 in some, so the
// final setnz sees both values), this+4 -> owner block (0x1200 bytes, compared); owner+0xD90 is 0 in half the cases (the owner+0x1161 OR); owner+0x1256 -> a second block whose byte +0x478
// is 0 or not. EAX compared in full (request word bits 8..31 with AL = word != 0).
#include "lab.h"
#include "../../src/engine/FUN_00528a00.cpp"

LAB_TEST(0x00528A00, 431, FUN_00528a00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00528A00;
    alignas(16) static uint8_t self[0x10], own[0x1200], sub[0x480];
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(own, sizeof own); sc.add(sub, sizeof sub);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, own, sizeof own); lab::fill(c.rng, sub, sizeof sub);
        uint32_t req = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: req &= 0x7Fu; break;                       // bits 0..6 only, the rest 0
            case 1: req = c.rng.below(8) == 0 ? 0u : (req & 0x7Fu) | (c.rng.u32() & 0xFFFFFF00u); break;
            case 2: req &= 0x0Fu | (c.rng.coin() ? 0x10u : 0u); break;  // b5 = b6 = 0: the ready test can pass
            default: break;
        }
        lab::put32(self, 0x8, req);
        lab::putp(self, 0x4, own);
        if (c.rng.coin()) lab::put32(own, 0xD90, 0);
        if (c.rng.coin()) own[0x1161] = c.rng.coin() ? 0 : 1;
        lab::putp(own, 0x1256, sub);
        if (c.rng.coin()) sub[0x478] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::FUN_00528a00(self, nullptr); });
    }
}
