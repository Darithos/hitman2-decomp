// Differential test: FUN_00428c60 (0x00428C60, __thiscall, 1 stack arg, RET 4, global 0x006A8C58 = allocator object pointer) against the original. Block `blk` (size dword at +0x5A = 4..0x60,
// trailer dword at blk+size-4 zero or not) in its own block; the allocator's slots 51 (1 arg) and 18 (3 args) and the direct call 0x005B06D0 (thiscall RET 8) are mocked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428c60.cpp"

LAB_TEST(0x00428C60, 106, FUN_00428c60) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00428C60;
    lab::MockVT vt;
    vt.set(51, (void*)&lab::MockU32<51, uint32_t>::fn);
    vt.set(18, (void*)&lab::MockU32<18, uint32_t, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x005B06D0, (void*)&lab::MockU32<0x005B06D0, uint32_t, uint32_t>::fn);
    cm.sites({0x00428CA4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t blk[0x100];
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        lab::put32(blk, 0x5A, 4 + c.rng.below(0x4C));
        const uint32_t size = lab::get32(blk, 0x5A);
        if (c.rng.below(3) == 0) lab::put32(blk, size - 4, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, blk); }, [&] { return h2::impl::FUN_00428c60(self, nullptr, blk); });
    }
}
