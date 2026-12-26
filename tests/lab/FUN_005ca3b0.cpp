// Differential test: FUN_005ca3b0 (0x005CA3B0) against the original code (__thiscall, one stack argument, RET 4): AL = byte [ [this+8] + [a] ], bits 8..31 = those of [this+8] (`mov eax,[ecx+8]`
// then `mov al,..`). [this+8] points into a data block at a random (unaligned, varied low byte) position; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005ca3b0.cpp"

LAB_TEST(0x005CA3B0, 15, FUN_005ca3b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CA3B0;
    alignas(16) uint8_t self[0x20], arg[0x10], data[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    sc.add(data, sizeof data);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, data, sizeof data);
        lab::putp(self, 8, data + c.rng.below(0x100));
        lab::put32(arg, 0, c.rng.below(0x100));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005ca3b0(self, nullptr, arg); });
    }
}
