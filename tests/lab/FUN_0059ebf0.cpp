// Differential test: FUN_0059ebf0 (0x0059EBF0) against the original code. __thiscall, 2 stack arguments (RET 8), EAX is written only as AX: the original runs through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`), all 32 bits are compared. The arguments are read as WORD (index) and BYTE (mode): their upper bytes are random.
// The table index is kept small so that this+0x99+4*index stays inside the mock block.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0059ebf0.cpp"

LAB_TEST(0x0059EBF0, 31, FUN_0059ebf0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x0059EBF0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x240];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t mode = c.rng.u32();
        uint32_t index = c.rng.u32();
        if ((mode & 1u) != 0) index = (index & 0xFFFF0000u) | c.rng.below(0x80);   // the table read needs a small low word
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index, mode); }, [&] { return h2::impl::FUN_0059ebf0(self, k, index, mode); });
    }
}
