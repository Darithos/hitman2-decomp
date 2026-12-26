// Differential test: FUN_005f3100 (0x005F3100) against the original code: six stack arguments (RET 0x18, ECX/EDX not read): `r = 0x005D4FD0(a2) ; *a3 = r ; *a4 = a2 ; *a5 = 0 ; *a6 = 0 ; al = 1`,
// EAX = (a5 & 0xFFFFFF00) | 1 (the last full write is `mov eax,[esp+0x1c]`).
//  * 0x005D4FD0 (__cdecl, one stack argument, plain RET, ECX not read: `push esi ; call ; add esp,4`) is mocked at its site 0x005F3106 by a __cdecl mock that logs the argument and returns a random EAX;
//  * the four out-pointers are drawn from four 16-byte blocks at random, so they often ALIAS each other (the store order *a3, *a4, *a5, *a6 then shows in the post-state), and the returned a5 pointer
//    (its low byte is masked off in EAX) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f3100.cpp"

namespace {
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x005D4FD0, nullptr, size);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F3100, 52, FUN_005f3100) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, uint32_t, uint32_t*, uint32_t*, uint32_t*, uint32_t*);
    const Fn original = (Fn)0x005F3100;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&MAlloc);
    cm.sites({0x005F3106});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[4][16];
    lab::Scene sc;
    for (auto& b : blk) sc.add(b, sizeof b);
    for (int i = 0; i < 4000; ++i) {
        for (auto& b : blk) lab::fill(c.rng, b, sizeof b);
        uint32_t* p[4];
        for (auto& q : p) q = (uint32_t*)blk[c.rng.below(4)];
        if (c.rng.below(2) == 0) { p[0] = (uint32_t*)blk[0]; p[1] = (uint32_t*)blk[1]; p[2] = (uint32_t*)blk[2]; p[3] = (uint32_t*)blk[3]; }
        const uint32_t a1 = c.rng.u32();
        const uint32_t size = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1, size, p[0], p[1], p[2], p[3]); },
                  [&] { return h2::impl::FUN_005f3100(nullptr, nullptr, a1, size, p[0], p[1], p[2], p[3]); });
    }
}
