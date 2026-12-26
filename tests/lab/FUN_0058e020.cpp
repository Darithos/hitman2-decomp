// Differential test: FUN_0058e020 (0x0058E020, `mov eax,0x693aa4 ; ret`) against the original code. No argument, ECX unread; the full EAX (the ADDRESS
// 0x00693AA4) is compared. The global is never accessed, so no fixture; a scratch block keeps the Scene non-empty (a stray write would show in it).
#include "lab.h"
#include "../../src/engine/FUN_0058e020.cpp"

LAB_TEST(0x0058E020, 6, FUN_0058e020) {
    typedef void*(__cdecl * Fn)();
    const Fn original = (Fn)0x0058E020;
    alignas(16) uint8_t pad[0x10];
    lab::Scene sc;
    sc.add(pad, sizeof pad);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, pad, sizeof pad);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0058e020(nullptr, nullptr); });
    }
}
