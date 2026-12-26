// Differential test: ZItemTemplateAmmo_ctor (0x004784C0) against the original code. Mocked: the base constructor 0x004729F0 (thiscall, 3 stack args, RET 12; it overwrites the WHOLE
// 0xB0-byte object with scripted dwords so the set of fields the constructor writes and the store order show up in the post-state) and the allocator 0x004DFA10 (cdecl, 1 arg), which
// hands out one of two prepared random blocks per requested size (0x50 / 0x14) so the zero-fill (rep stosd) of the arrays is visible. EAX = this (two objects: EAX follows ECX).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateAmmo_ctor.cpp"

namespace {
alignas(16) uint8_t g_big[2][0x60];     // 0x50-byte arrays + 0x10 guard bytes that nobody may touch
alignas(16) uint8_t g_small[2][0x24];   // 0x14-byte arrays + guard

uint32_t __fastcall MockBase(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x004729F0, self, a, b, c);
    for (size_t k = 0; k < 0xB0; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl MockAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    uint8_t* p = (n == 0x50u) ? g_big[r & 1] : g_small[r & 1];
    return (uint32_t)(uintptr_t)p;
}
} // namespace

LAB_TEST(0x004784C0, 242, ZItemTemplateAmmo_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004784C0;
    lab::CallMocks cm;
    cm.mock(0x004729F0, (void*)&MockBase);
    cm.mock(0x004DFA10, (void*)&MockAlloc);
    cm.sites({0x004784F0, 0x0047853B, 0x00478573});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0xC0];                                      // 0xB0-byte object + guard
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(g_big[0], sizeof g_big[0]);
    sc.add(g_big[1], sizeof g_big[1]);
    sc.add(g_small[0], sizeof g_small[0]);
    sc.add(g_small[1], sizeof g_small[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, g_big[0], sizeof g_big[0]);
        lab::fill(c.rng, g_big[1], sizeof g_big[1]);
        lab::fill(c.rng, g_small[0], sizeof g_small[0]);
        lab::fill(c.rng, g_small[1], sizeof g_small[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::ZItemTemplateAmmo_ctor(self, nullptr, a0, a1, a2); });
    }
}
