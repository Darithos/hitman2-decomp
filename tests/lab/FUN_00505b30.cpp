// Differential test: FUN_00505b30 (0x00505B30, `mov eax,0x68DD04 ; ret`) against the original code. __cdecl, no argument; EAX = the address of a global (no access to it). The global
// is address-of only (not gated), so nothing is declared; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_00505b30.cpp"

LAB_TEST(0x00505B30, 6, FUN_00505b30) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00505B30;
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00505b30(); });
}
