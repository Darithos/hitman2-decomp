// Differential test: ZHITMAN2_MayUseItem (0x00518110, __thiscall with an unused `this`, RET 4) against the original code. `repe cmpsb` of the argument against the 15 bytes at the global
// 0x0068F64C (declared with 16 bytes: random per case, never written). Driven: identical 15 bytes (result 0), one differing byte at every position, a differing byte 16 (not compared),
// fully random. EAX is garbage-preloaded so only a function that writes ALL of EAX (xor eax,eax; setnz al) passes.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZHITMAN2_MayUseItem.cpp"

LAB_TEST(0x00518110, 28, ZHITMAN2_MayUseItem) {
    typedef uint32_t(__stdcall * Fn)(const char*);                    // ECX unused: any receiver
    lab::EaxThunk th(0x00518110);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t arg[0x20];
    lab::Scene sc;
    sc.add(arg, sizeof arg);
    sc.global(0x0068F64C, 16);
    for (int i = 0; i < 5000; ++i) {
        sc.randomizeGlobals(c.rng);
        lab::fill(c.rng, arg, sizeof arg);
        const uint32_t mode = c.rng.below(6);
        if (mode != 0) {                                              // start from an exact copy of the global
            for (int j = 0; j < 15; ++j) arg[j] = sc.getG<uint8_t>(0x0068F64C + j);
            if (mode == 1) { /* equal */ }
            else if (mode == 5) arg[15] ^= 0x5A;                      // byte 16 is not part of the compare
            else arg[c.rng.below(15)] ^= (uint8_t)(1u + c.rng.below(255));
        }
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original((const char*)arg); },
                  [&] { return h2::impl::ZHITMAN2_MayUseItem(nullptr, nullptr, (const char*)arg); });
    }
}
