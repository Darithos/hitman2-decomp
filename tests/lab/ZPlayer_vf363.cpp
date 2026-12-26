// Differential test: ZPlayer_vf363 (0x0045C320) against the original code.
#include "lab.h"
#include "../../src/player/ZPlayer_vf363.cpp"

LAB_TEST(0x0045C320, 105, ZPlayer_vf363) {
    typedef void*(__thiscall * Fn)(void*, void*);                   // EAX = out (arg1)
    const Fn original = (Fn)0x0045C320;
    alignas(16) uint8_t big[0x200], objb[0x90];
    lab::Scene sc;
    sc.add(big, sizeof big);
    sc.add(objb, sizeof objb);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, big, sizeof big);
        lab::fill(c.rng, objb, sizeof objb);
        uint8_t* out = big + 0x100;
        uint8_t* obj = objb;
        switch (c.rng.below(8)) {                                   // an object overlapping the output record: the original reads obj+0x60/+0x64 after writing out
            case 0: obj = out - 0x54; break;
            case 1: obj = out - 0x58; break;
            case 2: obj = out - 0x50; break;
            case 3: obj = out - 0x64; break;
            default: break;
        }
        if (obj == objb) {
            lab::putF(objb, 0x70, c.rng.f(-50.0f, 50.0f));
            lab::putF(objb, 0x78, c.rng.f(-50.0f, 50.0f));
            switch (c.rng.below(4)) {
                case 0: lab::put32(objb, 0x70, lab::specialF32(c.rng)); lab::put32(objb, 0x78, lab::specialF32(c.rng)); break;
                case 1: lab::put32(objb, 0x64, c.rng.below(10)); lab::put32(objb, 0x60, c.rng.below(10)); break;   // small / zero differences
                case 2: lab::put32(objb, 0x64, 0x80000000u); lab::put32(objb, 0x60, c.rng.below(3)); break;      // wraps
                default: break;
            }
        }
        if (c.rng.below(5) == 0) lab::put32(out, 0, 0); else lab::putp(out, 0, obj);
        sc.save();
        void* ro = nullptr;
        lab::Orig(c, [&] { ro = original(nullptr, out); });
        sc.keepOrig();
        void* const rm = h2::impl::ZPlayer_vf363(nullptr, nullptr, out);
        c.eq32((uint32_t)(uintptr_t)ro, (uint32_t)(uintptr_t)rm, "returns out (arg1)");
        sc.compare(c, "post-state");
    }
}
