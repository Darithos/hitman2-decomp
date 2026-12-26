// Differential test: FUN_00462fe0 (0x00462FE0, __thiscall, one stack argument, RET 4) against the original code: stores the argument in the unaligned dword at this+0x1AF; EAX = the argument
// (compared in full). The block around the store is random so a wrong offset / width shows in the post-state.
#include "lab.h"
#include "../../src/engine/FUN_00462fe0.cpp"

LAB_TEST(0x00462FE0, 13, FUN_00462fe0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00462FE0;
    alignas(16) uint8_t self[0x1C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00462fe0(self, nullptr, a); });
    }
}
