// Differential test: FUN_00428c00 (0x00428C00, __thiscall(n), RET 4) against the original code. The allocator 0x005B07F0 (__thiscall on [this+0x2C], two stack arguments, RET 8) is mocked
// and returns a small offset into the pool block (the function stores the header at blk+0x5A and the trailer at blk+size-4, both inside the block and compared by the Scene); the global
// object pointer 0x006A8C58 is a Scene pointer fixture whose vtable slot 18 (= [vtable+0x48], THREE stack arguments, RET 12) is a mock (its result is not used by the function).
// n covers every residue mod 16 and large values (wrap). EAX = the block address.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428c00.cpp"

namespace {
uint32_t __fastcall T8c00Alloc(void* ecx, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005B07F0, ecx, a, b);
    return 4u + (lab::ret32() & 0x3Fu);                         // >= 4: size 0 (n wrap) stores the trailer at blk-4
}
} // namespace

LAB_TEST(0x00428C00, 89, FUN_00428c00) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00428C00;
    lab::CallMocks cm;
    cm.mock(0x005B07F0, (void*)&T8c00Alloc);
    cm.sites({0x00428C2A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&lab::MockU32<18, uint32_t, uint32_t, uint32_t>::fn);   // [vtable+0x48] of the object in 0x006A8C58 (vtable address unknown)
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t pool[0x300];
    alignas(16) uint8_t gobj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    sc.globalPtr(0x006A8C58, gobj, sizeof gobj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::fill(c.rng, gobj, sizeof gobj);
        lab::putp(gobj, 0, vt.slot);
        lab::putp(self, 0x30, pool);
        uint32_t n = c.rng.below(0xB0);
        if (c.rng.below(8) == 0) n = 0xFFFFFFF0u + c.rng.below(16);   // wrap-around: size 3 / 0x0..
        if (n > 0xB0 && n < 0xFFFFFF00u) n = 0xB0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_00428c00(self, nullptr, n); });
    }
}
