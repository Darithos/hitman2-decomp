// Differential test: FUN_006192e0 (0x006192E0) against the original code (__thiscall, one stack argument, RET 4): [this]=0x00663F9C, [this+5]=0 (dword), [this+4]=low byte of the argument,
// EAX = this. The object is random-filled; the argument has random upper bytes (only the low byte is stored). Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_006192e0.cpp"

LAB_TEST(0x006192E0, 25, FUN_006192e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x006192E0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flag = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::FUN_006192e0(self, nullptr, flag); });
    }
}
