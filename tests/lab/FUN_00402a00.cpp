// Differential test: FUN_00402a00 (0x00402A00, `mov dword ptr [0x6a5428],0x6a5430 ; ret`) against the original code. The global dword 0x006A5428 is declared
// (8 bytes, so a wider store would show), randomised per case and compared afterwards. The original never writes EAX: it is called through lab::EaxThunk with a
// random entry EAX, the same value is passed as `entryEax`, and all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00402a00.cpp"

LAB_TEST(0x00402A00, 11, FUN_00402a00) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x00402A00);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t pad[0x10];
    lab::Scene sc;
    sc.add(pad, sizeof pad);
    sc.global(0x006A5428, 8);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, pad, sizeof pad);
        sc.randomizeGlobals(c.rng);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00402a00(nullptr, k); });
    }
}
