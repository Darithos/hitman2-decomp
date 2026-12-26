// Differential test: ZMusicControl::SetHistory (0x004AA1C0) against the original code (no branch, no call). EAX = the old dword at this+0x1F9; both unaligned dwords are compared
// through the post-state of the block.
#include "lab.h"
#include "../../src/engine/ZMusicControl_SetHistory.cpp"

LAB_TEST(0x004AA1C0, 25, ZMusicControl_SetHistory) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004AA1C0;
    alignas(16) uint8_t self[0x210];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZMusicControl_SetHistory(self, nullptr, v); });
    }
}
