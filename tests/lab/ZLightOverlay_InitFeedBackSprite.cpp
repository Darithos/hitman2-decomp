// Differential test: ZLightOverlay_InitFeedBackSprite (0x0047AFB0) against the original code. __thiscall, no stack argument, plain RET; EAX = the sprite record pointer (full EAX compared).
// The allocator 0x004DFA10 (__cdecl, one stack argument, plain RET; mocked at 0x0047AFB5 and 0x0047AFC8) logs its argument and returns one of two test blocks chosen by the argument (8 -> header
// block, 0x44 -> sprite block). The float this+0x18 is driven through random finite values, zero, negatives, huge values (the doubling overflows to infinity at the float store), denormals and NaNs
// (quiet and signalling); the result is compared bitwise in the blocks. Run at FNLAB_PC 24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLightOverlay_InitFeedBackSprite.cpp"

namespace {
alignas(16) uint8_t g_hdr[0x20];
alignas(16) uint8_t g_spr[0x80];
void* __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return n == 8 ? (void*)g_hdr : (void*)g_spr;
}
}

LAB_TEST(0x0047AFB0, 122, ZLightOverlay_InitFeedBackSprite) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047AFB0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.sites({0x0047AFB5, 0x0047AFC8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_hdr, sizeof g_hdr);
    sc.add(g_spr, sizeof g_spr);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_hdr, sizeof g_hdr);
        lab::fill(c.rng, g_spr, sizeof g_spr);
        lab::put32(self, 0x18, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZLightOverlay_InitFeedBackSprite(self, nullptr); });
    }
}
