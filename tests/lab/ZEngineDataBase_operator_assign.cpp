// Differential test: ZEngineDataBase_operator_assign (0x00401BC0, __thiscall RET 4, EAX = this) against the original code.
// One 0x18000-byte random arena holds `this` and `other` (both 0x5D87 bytes); the whole arena is compared afterwards. Four placements per iteration cycle:
//   other == this (the two address compares skip their copies), disjoint, a small overlap (other = this +/- 1..64) and a large overlap (+/- 0x40..0x5000):
//   the overlapping cases check that every read happens before the stores that follow it, as in the original.
// Direct call 0x005B2B60 (__thiscall RET 4, the string member's operator=) is mocked: it logs ECX and its argument and writes two scripted dwords into its
// destination (this+0xBB7 and this+0xC33), so a later read of an overlapping source shows whether the copies after it run after the call.
// REDUCED single-step tracing: only the first 24 of 3,000 iterations single-step the original (and ours, register check): one traced original runs ~125,000 steps
// (the 0x4000-byte byte loop alone ~115,000), 3,000 traced cases would exceed the host's 180 s watchdog; the 24 traced cases cover every placement six times.
#include <cstring>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_operator_assign.cpp"

namespace {
alignas(16) uint8_t ZEDBAssign_arena[0x18000];

uint32_t __fastcall ZEDBAssign_M5B2B60(void* self, void*, const void* src) {
    lab::rec(0x005B2B60, self, src);
    lab::put32(self, 0, lab::ret32());
    lab::put32(self, 0x7C, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00401BC0, 1279, ZEngineDataBase_operator_assign) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00401BC0;
    lab::CallMocks cm;
    cm.mock(0x005B2B60, (void*)&ZEDBAssign_M5B2B60);
    cm.sites({0x00401E45});
    if (!cm.ok()) c.fail("call mock setup failed");
    uint8_t* const arena = ZEDBAssign_arena;
    lab::Scene sc;
    sc.add(arena, sizeof ZEDBAssign_arena);
    c.traced = 3000 - 24;                                 // REDUCED: only 24 traced (single-stepped) cases, see the header (~125,000 steps per traced original)
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, arena, sizeof ZEDBAssign_arena);
        uint8_t* self = arena + 0x8000;
        uint8_t* other = self;
        switch (i % 4) {
        case 0: other = self; break;
        case 1: other = (c.rng.u32() & 1) ? arena + 0x100 + (c.rng.u32() % 0x1000) : arena + 0x10000 + (c.rng.u32() % 0x2000); break;
        case 2: { const int k = 1 + (int)(c.rng.u32() % 64); other = (c.rng.u32() & 1) ? self + k : self - k; break; }
        default: { const int k = 0x40 + (int)(c.rng.u32() % 0x4FC0); other = (c.rng.u32() & 1) ? self + k : self - k; break; }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZEngineDataBase_operator_assign(self, nullptr, other); });
    }
}
