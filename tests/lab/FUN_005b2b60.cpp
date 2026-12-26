// Differential test: FUN_005b2b60 (0x005B2B60, __thiscall(a1), RET 4) against the original code. self (0x90 bytes: [0] = the character pointer, +4 = the 0x7C-byte inline buffer) is either empty-inline
// ([0] = self+4) or heap-backed ([0] = oldbuf: released through the allocator); a1 is self itself (early return), null (the default string at the .data address 0x006A537C, declared as a 0x100-byte global block
// with a random length 0..0x7E plus a few long ones) or an object whose [0] points at a random NUL-terminated string of length 0..0x7E / 0x7B..0x7D (the 0x7C inline boundary) / long. The allocator pointer global
// 0x006A8C58 (reached through the .rdata constant 0x006643CC) switches per iteration between a mock allocator (slot 3 = free, slot 1 = alloc, one stack argument each, RET 4) and null (then the CRT free 0x005A0D12
// (site 0x005B2B8F) and the CRT alloc 0x005A0D7B (sites 0x005B2BD6, 0x005B2C37), both __cdecl one argument, are mocks). Full EAX (= this) and the post-state of every block compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b2b60.cpp"

namespace {
uint8_t* g_newbuf_5b2b60 = nullptr;
uint32_t __cdecl k5b2b60_Free(uint32_t p) { lab::rec(0x005A0D12, nullptr, p); return lab::ret32(); }
uint32_t __cdecl k5b2b60_Alloc(uint32_t n) { lab::rec(0x005A0D7B, nullptr, n); return (uint32_t)(uintptr_t)g_newbuf_5b2b60; }
uint32_t __fastcall k5b2b60_Slot1(void* self, void*, uint32_t n) { lab::rec(1, self, n); return (uint32_t)(uintptr_t)g_newbuf_5b2b60; }
uint32_t __fastcall k5b2b60_Slot3(void* self, void*, uint32_t p) { lab::rec(3, self, p); return lab::ret32(); }
} // namespace

LAB_TEST(0x005B2B60, 259, FUN_005b2b60) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B2B60;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&k5b2b60_Free);
    cm.mock(0x005A0D7B, (void*)&k5b2b60_Alloc);
    cm.sites({0x005B2B8F, 0x005B2BD6, 0x005B2C37});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t a1obj[0x10];
    alignas(16) uint8_t str[0x120];
    alignas(16) uint8_t oldbuf[0x40];
    alignas(16) uint8_t newbuf[0x220];
    alignas(16) uint8_t alloc[0x40];
    g_newbuf_5b2b60 = newbuf;
    lab::MockVT avt;
    avt.set(1, (void*)&k5b2b60_Slot1);
    avt.set(3, (void*)&k5b2b60_Slot3);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1obj, sizeof a1obj);
    sc.add(str, sizeof str);
    sc.add(oldbuf, sizeof oldbuf);
    sc.add(newbuf, sizeof newbuf);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    sc.global(0x006A537C, 0x100);
    auto pickLen = [&]() -> uint32_t {
        switch (c.rng.below(6)) {
            case 0: return 0x7B + c.rng.below(3);
            case 1: return c.rng.below(4);
            case 2: return 0x7F + c.rng.below(0x60);
            default: return c.rng.below(0x7F);
        }
    };
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1obj, sizeof a1obj);
        lab::fill(c.rng, str, sizeof str);
        lab::fill(c.rng, oldbuf, sizeof oldbuf);
        lab::fill(c.rng, newbuf, sizeof newbuf);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.coin()) sc.globalPtr(0x006A8C58, alloc, sizeof alloc); else sc.globalPtr(0x006A8C58, nullptr, 0);
        sc.randomizeGlobals(c.rng);
        const uint32_t glen = pickLen() & 0xFFu;
        for (uint32_t k = 0; k < glen; ++k) sc.setG<uint8_t>(0x006A537C + k, (uint8_t)(1 + c.rng.below(255)));
        sc.setG<uint8_t>(0x006A537C + glen, 0);
        if (c.rng.coin()) lab::putp(self, 0, self + 4); else lab::putp(self, 0, oldbuf);
        const uint32_t slen = pickLen();
        for (uint32_t k = 0; k < slen; ++k) if (str[k] == 0) str[k] = 'z';
        str[slen] = 0;
        lab::putp(a1obj, 0, str);
        void* a1 = a1obj;
        switch (c.rng.below(8)) {
            case 0: a1 = self; break;
            case 1: a1 = nullptr; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); },
                  [&] { return h2::impl::FUN_005b2b60(self, nullptr, a1); });
    }
    g_newbuf_5b2b60 = nullptr;
}
