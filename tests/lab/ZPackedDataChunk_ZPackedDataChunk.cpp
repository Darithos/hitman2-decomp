// Differential test: ZPackedDataChunk_ZPackedDataChunk (0x005B6B00, constructor) against the original: a byte and four dwords zeroed, a dword set to 6 (all at odd offsets of a packed layout),
// EAX = this. The block is bigger than the object so a write past the end shows up.
#include "lab.h"
#include "../../src/engine/ZPackedDataChunk_ZPackedDataChunk.cpp"

LAB_TEST(0x005B6B00, 26, ZPackedDataChunk_ZPackedDataChunk) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B6B00;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZPackedDataChunk_ZPackedDataChunk(self, nullptr); });
    }
}
