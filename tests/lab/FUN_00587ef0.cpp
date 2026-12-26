// Differential test: FUN_00587ef0 (0x00587EF0, `mov eax,0x695f48 ; ret`) against the original code. No argument, ECX unread; the full EAX (the ADDRESS
// 0x00695F48) is compared. The global is never accessed, so no fixture; a scratch block keeps the Scene non-empty (a stray write would show in it).
#include "lab.h"
#include "../../src/engine/FUN_00587ef0.cpp"

LAB_TEST(0x00587EF0, 6, FUN_00587ef0) {
    typedef void*(__cdecl * Fn)();
    const Fn original = (Fn)0x00587EF0;
    alignas(16) uint8_t pad[0x10];
    lab::Scene sc;
    sc.add(pad, sizeof pad);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, pad, sizeof pad);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00587ef0(nullptr, nullptr); });
    }
}
