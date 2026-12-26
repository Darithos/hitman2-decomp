// Differential test: ZConditionList_ctor (0x0046B220) against the original code. Lab v2: the base constructor 0x00444DA0 (thiscall, 3 stack args) and the allocator 0x004DFA10 (__cdecl,
// 1 stack arg; called twice) are mocked (callmock.h). The allocator returns 0 about half of the time, else a pointer into one of four 0x20-byte pool blocks (the original writes
// hdr+4 / hdr+8 / hdr+0 through it, so the pool is part of the post-state; the 0x190-byte buffer pointer stored at hdr+0 is whatever the second allocation returned, null included).
// The base constructor mock fills the whole object so a dropped field store shows. EAX = this (full 32 bits). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZConditionList_ctor.cpp"

namespace {
alignas(16) uint8_t g_pool[4][0x20];
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10u, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r & 1) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_pool[(r >> 1) & 3])) : 0u;
}
uint32_t __fastcall M444DA0(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00444DA0, self, a1, a2, a3);
    memset(self, static_cast<int>((lab::ret32() & 0x7F) | 0x80), 0x80);
    lab::put32(self, 0x24, lab::ret32());
    lab::put32(self, 0x62, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0046B220, 190, ZConditionList_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046B220;
    lab::CallMocks cm;
    cm.mock(0x00444DA0, (void*)&M444DA0);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.sites({0x0046B250, 0x0046B25D, 0x0046B283});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& p : g_pool) sc.add(p, sizeof p);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& p : g_pool) lab::fill(c.rng, p, sizeof p);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZConditionList_ctor(self, nullptr, a1, a2, a3); });
    }
}
