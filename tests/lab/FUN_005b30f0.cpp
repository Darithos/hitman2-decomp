// Differential test: FUN_005b30f0 (0x005B30F0) against the original code. Register convention: ECX = size, no stack argument, plain RET; EAX = the allocation result, compared in full.
// The allocator global 0x006A8C58 (reached through the .rdata cell 0x006643CC) is an object with a mock vtable (slot 1, RET 4) or null (a third of the time), in which case the CRT
// malloc 0x005A0D7B (__cdecl, one argument, mocked at its call site) gets the size masked with 0x1FFFFFFF (sizes with the top three bits set are driven).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b30f0.cpp"

namespace {
uint32_t __cdecl MMalloc(uint32_t n) {
    lab::rec(0x005A0D7B, nullptr, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B30F0, 36, FUN_005b30f0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t);
    const Fn original = (Fn)0x005B30F0;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.sites({0x005B310B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t size = c.rng.below(3) == 0 ? (c.rng.u32() | 0xE0000000u) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(size); }, [&] { return h2::impl::FUN_005b30f0(size, c.rng.u32()); });
    }
}
