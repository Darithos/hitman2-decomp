// Differential test: FUN_005df790 (0x005DF790, __thiscall(str), RET 4): string assign with a 16-bit capacity at +0x10 and a buffer pointer at +0xC. free 0x005F4400 (site 0x005DF7B2) and
// allocator 0x005D4FD0 (site 0x005DF7CE) are __cdecl one-argument mocks; the allocator returns a test block. EAX = (X & ~0xFF) | 1 where X is the allocator result or capacity-1.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005df790.cpp"

namespace {
uint8_t* g_t5df790_buf;
uint32_t __cdecl T5DF790Alloc(uint32_t n) {
    lab::rec(0x005D4FD0, nullptr, n);
    return (uint32_t)(uintptr_t)g_t5df790_buf;
}
uint32_t __cdecl T5DF790Free(uint32_t p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DF790, 98, FUN_005df790) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005DF790;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&T5DF790Alloc);
    cm.mock(0x005F4400, (void*)&T5DF790Free);
    cm.sites({0x005DF7B2, 0x005DF7CE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t oldBuf[0x40];
    alignas(16) uint8_t newBuf[0x40];
    alignas(16) uint8_t str[0x30];
    g_t5df790_buf = newBuf;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(oldBuf, sizeof oldBuf);
    sc.add(newBuf, sizeof newBuf);
    sc.add(str, sizeof str);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, oldBuf, sizeof oldBuf);
        lab::fill(c.rng, newBuf, sizeof newBuf);
        lab::fill(c.rng, str, sizeof str);
        const uint32_t len = c.rng.below(24);
        for (uint32_t k = 0; k < len; ++k) str[k] |= 1;          // non-zero characters
        str[len] = 0;
        uint32_t cap;
        switch (c.rng.below(4)) {
            case 0: cap = len + 1; break;                           // exactly fits
            case 1: cap = len; break;                               // one short
            case 2: cap = 0; break;
            default: cap = c.rng.below(40); break;
        }
        h2::wr<uint16_t>(self, 0x10, (uint16_t)cap);
        h2::wr<uint32_t>(self, 0xc, (uint32_t)(uintptr_t)oldBuf);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (const char*)str); }, [&] { return h2::impl::FUN_005df790(self, nullptr, (const char*)str); });
    }
}
