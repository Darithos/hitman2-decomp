// Differential test: FUN_00534cb0 (0x00534CB0, `mov eax,0x6913e4 ; ret`) against the original code. No call, no memory access: the full EAX is compared (it is the address 0x006913E4 on both
// sides). The original is entered with a random EAX (lab::EaxThunk) to prove that EAX is overwritten in full.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00534cb0.cpp"

LAB_TEST(0x00534CB0, 6, FUN_00534cb0) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x00534CB0);
    const Fn original = th.as<Fn>();
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00534cb0(); });
    }
}
