// Differential test: FUN_0056c7c0 (0x0056C7C0): allocate n dwords (0x005C9380, __stdcall RET 4, mocked at 0x0056C7CC) and copy [first,last) into the result. __stdcall RET 12.
// The mock returns a chosen destination (a fresh block, a block that OVERLAPS the source, or null: a null destination is only driven with at most one element, because the original then
// stores at 4, 8, ... and page 0 cannot be mapped). n = 0 skips the allocation (EAX = 0, same null-destination restriction). The mock logs its argument n << 2.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0056c7c0.cpp"

namespace {
uint32_t g_dst = 0;
uint32_t __stdcall M5C9380(uint32_t bytes) {
    lab::rec(0x005C9380, nullptr, bytes);
    return g_dst;
}
} // namespace

LAB_TEST(0x0056C7C0, 60, FUN_0056c7c0) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, const void*, const void*);
    const Fn original = (Fn)0x0056C7C0;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&M5C9380);
    cm.sites({0x0056C7CC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t src[0x80];
    alignas(16) uint8_t dst[0x80];
    lab::Scene sc;
    sc.add(src, sizeof src);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, dst, sizeof dst);
        uint32_t k = c.rng.below(17);                                   // number of dwords in [first, last)
        if ((i & 7) == 0) k = 0;
        if ((i & 7) == 1) k = 1;
        uint32_t n = (i & 3) == 0 ? 0u : (i & 3) == 1 ? k : c.rng.u32();
        const uint32_t first = (uint32_t)(uintptr_t)(src + 4 * c.rng.below(4));
        const uint32_t last = first + 4 * k;
        switch (c.rng.below(4)) {
            case 0: g_dst = (uint32_t)(uintptr_t)(dst + 4 * c.rng.below(4)); break;
            case 1: g_dst = (uint32_t)(uintptr_t)(src + 4 * c.rng.below(8)); break;   // overlapping source/destination
            case 2: g_dst = (uint32_t)(uintptr_t)(dst + 1); break;                      // unaligned
            default: g_dst = (k <= 1) ? 0u : (uint32_t)(uintptr_t)dst; break;           // null destination only for <= 1 element
        }
        if (n == 0 && k > 1) n = 5;                                     // keep n == 0 (destination 0) to the harmless cases
        if (n == 0 && k > 1) continue;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(n, (const void*)(uintptr_t)first, (const void*)(uintptr_t)last); },
                  [&] { return h2::impl::FUN_0056c7c0(nullptr, nullptr, n, first, last); });
    }
}
