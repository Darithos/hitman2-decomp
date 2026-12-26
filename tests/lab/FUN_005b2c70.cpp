// Differential test: FUN_005b2c70 (0x005B2C70, __thiscall(a1), RET 4) against the original code. self (0x90 bytes: [0] = the character pointer, +4 = the 0x7C-byte inline buffer) holds either an inline string
// (length 0..0x7B, [0] = self+4: the in-place append when the total stays below 0x7C, else the grow path without a release) or a heap string (oldbuf, length 0..0x7F: grow path with a release); a1 is null /
// self (early returns) or an object whose [0] points at a NUL-terminated string of length 0..0x7E (or a few longer, so the totals straddle 0x7C). The allocator pointer global 0x006A8C58 (reached through the
// .rdata constant 0x006643CC) switches per iteration between a mock allocator (slot 1 = alloc and slot 3 = free, one stack argument each, RET 4) and null (CRT alloc 0x005A0D7B, site 0x005B2D20, and CRT free
// 0x005A0D12, site 0x005B2D87, both __cdecl one-argument mocks). Full EAX (= this) and the post-state of every block compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b2c70.cpp"

namespace {
uint8_t* g_newbuf_5b2c70 = nullptr;
uint32_t __cdecl k5b2c70_Free(uint32_t p) { lab::rec(0x005A0D12, nullptr, p); return lab::ret32(); }
uint32_t __cdecl k5b2c70_Alloc(uint32_t n) { lab::rec(0x005A0D7B, nullptr, n); return (uint32_t)(uintptr_t)g_newbuf_5b2c70; }
uint32_t __fastcall k5b2c70_Slot1(void* self, void*, uint32_t n) { lab::rec(1, self, n); return (uint32_t)(uintptr_t)g_newbuf_5b2c70; }
uint32_t __fastcall k5b2c70_Slot3(void* self, void*, uint32_t p) { lab::rec(3, self, p); return lab::ret32(); }
} // namespace

LAB_TEST(0x005B2C70, 298, FUN_005b2c70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B2C70;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&k5b2c70_Free);
    cm.mock(0x005A0D7B, (void*)&k5b2c70_Alloc);
    cm.sites({0x005B2D20, 0x005B2D87});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t a1obj[0x10];
    alignas(16) uint8_t str[0x120];
    alignas(16) uint8_t oldbuf[0x120];
    alignas(16) uint8_t newbuf[0x320];
    alignas(16) uint8_t alloc[0x40];
    g_newbuf_5b2c70 = newbuf;
    lab::MockVT avt;
    avt.set(1, (void*)&k5b2c70_Slot1);
    avt.set(3, (void*)&k5b2c70_Slot3);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1obj, sizeof a1obj);
    sc.add(str, sizeof str);
    sc.add(oldbuf, sizeof oldbuf);
    sc.add(newbuf, sizeof newbuf);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    auto fillStr = [&](uint8_t* p, uint32_t len) {
        for (uint32_t k = 0; k < len; ++k) if (p[k] == 0) p[k] = 'q';
        p[len] = 0;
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
        const bool inl = c.rng.coin();
        uint32_t inlLenB = 0;
        if (inl) {
            const uint32_t lenB = c.rng.below(4) == 0 ? 0x78 + c.rng.below(4) : c.rng.below(0x7C);
            inlLenB = lenB;
            lab::putp(self, 0, self + 4);
            fillStr(self + 4, lenB);
        } else {
            const uint32_t lenB = c.rng.below(0x80);
            lab::putp(self, 0, oldbuf);
            fillStr(oldbuf, lenB);
        }
        uint32_t lenA = c.rng.below(5) == 0 ? 0x70 + c.rng.below(0x40) : c.rng.below(0x40);
        if (inl && c.rng.below(3) == 0) {                                   // totals right at the 0x7C boundary (lenB + lenA + 1 = 0x7B / 0x7C / 0x7D)
            const int32_t want = 0x7B - static_cast<int32_t>(inlLenB) + static_cast<int32_t>(c.rng.below(3)) - 1;
            if (want >= 0) lenA = static_cast<uint32_t>(want);
        }
        fillStr(str, lenA);
        lab::putp(a1obj, 0, str);
        void* a1 = a1obj;
        switch (c.rng.below(10)) {
            case 0: a1 = self; break;
            case 1: a1 = nullptr; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); },
                  [&] { return h2::impl::FUN_005b2c70(self, nullptr, a1); });
    }
    g_newbuf_5b2c70 = nullptr;
}
