// Differential test: FUN_005ebd90 (0x005EBD90, __thiscall(outLen), RET 4) against the original code. st = [this+0x4A00]; p = 0x005D4FD0([st+0x136A]) (__cdecl, one argument, plain RET, mocked at
// site 0x005EBDA0: logs the length and returns a pointer into the destination block); then n = [st+0x136A] and src = [st+0x136E] are RE-READ (the mock rewrites the length half of the time, so a
// stale read fails), n bytes are copied (dwords then bytes) and *outLen = [st+0x136A] is stored. EAX = p. Lengths 0..0x23 cover every n/4 and n%4 combination.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ebd90.cpp"

namespace {
uint8_t* g_st5ebd90 = nullptr;
uint8_t* g_dst5ebd90 = nullptr;
uint32_t __cdecl M5ebd90(uint32_t n) {
    lab::rec(0x005D4FD0, nullptr, n);
    if ((lab::ret32() & 1) != 0) { const uint32_t m = lab::ret32() % 0x24u; std::memcpy(g_st5ebd90 + 0x136A, &m, 4); }   // the allocator changes the length: the copy must use the new one
    return (uint32_t)(uintptr_t)(g_dst5ebd90 + (lab::ret32() & 3u));
}
}

LAB_TEST(0x005EBD90, 70, FUN_005ebd90) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*);
    const Fn original = (Fn)0x005EBD90;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&M5ebd90);
    cm.sites({0x005EBDA0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x4A10], st[0x1400], src[0x60], dst[0x60], out[0x10];
    g_st5ebd90 = st;
    g_dst5ebd90 = dst;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(st, sizeof st);
    sc.add(src, sizeof src);
    sc.add(dst, sizeof dst);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, st, sizeof st);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, dst, sizeof dst);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0x4A00, st);
        const uint32_t pick = c.rng.below(4);
        const uint32_t n = pick == 0 ? 0u : pick == 1 ? 4u * c.rng.below(9) : c.rng.below(0x24);   // 0, multiples of 4, anything below 0x24
        lab::put32(st, 0x136A, n);
        lab::putp(st, 0x136E, src + c.rng.below(4));
        uint32_t* const outp = reinterpret_cast<uint32_t*>(out + 4 * c.rng.below(2));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, outp); }, [&] { return h2::impl::FUN_005ebd90(self, nullptr, outp); });
    }
}
