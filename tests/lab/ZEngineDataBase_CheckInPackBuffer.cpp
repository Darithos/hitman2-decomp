// Differential test: ZEngineDataBase_CheckInPackBuffer (0x004015E0) against the original code.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_CheckInPackBuffer.cpp"

LAB_TEST(0x004015E0, 43, ZEngineDataBase_CheckInPackBuffer) {
    typedef bool(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004015E0;
    alignas(16) uint8_t eng[0x1C87];
    alignas(16) uint8_t block[0x100];
    const uint32_t base = (uint32_t)(uintptr_t)(block + 8);          // the size header sits at block[0..3]
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, eng, sizeof eng);
        lab::fill(c.rng, block, sizeof block);
        const uint32_t size = c.rng.below(0x60);
        lab::put32(block, 0, size | (c.rng.u32() & 0xE0000000u));     // the top 3 bits are flags and must be ignored
        const bool haveBase = c.rng.below(8) != 0;
        lab::put32(eng, 0x1C47, haveBase ? base : 0u);
        uint32_t p;
        switch (c.rng.below(9)) {
            case 0: p = base - 1; break;
            case 1: p = base; break;
            case 2: p = base + size - 1; break;
            case 3: p = base + size; break;
            case 4: p = base + size + 1; break;
            case 5: p = 0; break;
            case 6: p = 0xFFFFFFFFu; break;
            case 7: p = base + c.rng.below(size + 4); break;
            default: p = c.rng.u32(); break;
        }
        const bool o = lab::Orig(c, [&] { return original(eng, (const void*)(uintptr_t)p); });
        const bool m = h2::impl::ZEngineDataBase_CheckInPackBuffer(eng, nullptr, (const void*)(uintptr_t)p);
        c.eq32(o, m, "return");
    }
}
