// Differential test: FUN_00510820 (0x00510820, `mov eax,0x0068EA38 ; ret`) against the original code. No input at all: the result is the constant address; compared in full (EAX 32 bits).
// EAX is preloaded with garbage before each call (EaxThunk) so a function that did not write all of EAX would show.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00510820.cpp"

LAB_TEST(0x00510820, 6, FUN_00510820) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x00510820);
    const Fn original = th.as<Fn>();
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00510820(); });
    }
}
