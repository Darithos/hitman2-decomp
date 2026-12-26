// Differential test: FUN_005e1310 (0x005E1310) against the original code. __thiscall, one stack argument (a pointer to the new capacity), RET 4. The array at [this+0] (8-byte entries,
// type byte at +4, count at this+8, 0..6 entries; the entries of type 4 hold pointers to mock objects whose slot 10 is called with no argument), the free 0x005F4400 (cdecl, 1 argument;
// mocked at 0x005E1343), the allocation 0x005D4FD0 (cdecl, 1 argument; mocked at 0x005E135C; returns 0 one time in four, else a test block). The capacity is 0, 1..8, or a value with the sign
// bit set (the signed `jl` skips the clearing loop).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e1310.cpp"

namespace {
alignas(16) uint8_t k1310_oldv[0x100], k1310_newv[0x100], k1310_objs[4][0x40], k1310_self[0x20];
lab::MockVT k1310_vt;
uint32_t __cdecl k1310_Free(uint32_t a) { lab::rec(0x005F4400, nullptr, a); return lab::ret32(); }
uint32_t __cdecl k1310_Alloc(uint32_t a) {
    lab::rec(0x005D4FD0, nullptr, a);
    return (lab::ret32() % 4 == 0) ? 0u : (uint32_t)(uintptr_t)k1310_newv;
}
} // namespace

LAB_TEST(0x005E1310, 127, FUN_005e1310) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, const uint32_t*);
    const Fn original = (Fn)0x005E1310;
    k1310_vt.set(10, (void*)&lab::MockU32<10>::fn);
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&k1310_Free);
    cm.mock(0x005D4FD0, (void*)&k1310_Alloc);
    cm.sites({0x005E1343, 0x005E135C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint32_t capBlk[2];
    lab::Scene sc;
    sc.add(k1310_oldv, sizeof k1310_oldv);
    sc.add(k1310_newv, sizeof k1310_newv);
    sc.add(k1310_objs, sizeof k1310_objs);
    sc.add(k1310_self, sizeof k1310_self);
    sc.add(capBlk, sizeof capBlk);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, k1310_oldv, sizeof k1310_oldv);
        lab::fill(c.rng, k1310_newv, sizeof k1310_newv);
        lab::fill(c.rng, k1310_objs, sizeof k1310_objs);
        lab::fill(c.rng, k1310_self, sizeof k1310_self);
        for (auto& o : k1310_objs) lab::putp(o, 0, k1310_vt.slot);
        const uint32_t count = c.rng.u32() % 7;
        for (uint32_t k = 0; k < count; ++k) {
            const bool t4 = c.rng.u32() % 2 == 0;
            lab::put32(k1310_oldv, 8 * k + 4, t4 ? 4u : [&] { const uint32_t x = c.rng.u32() & 0xFFu; return x == 4u ? 5u : x; }());
            if (t4) lab::putp(k1310_oldv, 8 * k, k1310_objs[c.rng.u32() % 4]);
        }
        lab::putp(k1310_self, 0, k1310_oldv);
        lab::put32(k1310_self, 4, c.rng.u32());
        lab::put32(k1310_self, 8, count);
        switch (c.rng.u32() % 4) {
            case 0: capBlk[0] = 0; break;
            case 1: capBlk[0] = 0x80000001u | (c.rng.u32() & 0x7FFFFFFFu) | 1u; capBlk[0] |= 0x80000000u; break;
            default: capBlk[0] = 1 + c.rng.u32() % 8; break;
        }
        capBlk[1] = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(k1310_self, nullptr, capBlk); },
                  [&] { return h2::impl::FUN_005e1310(k1310_self, nullptr, capBlk); });
    }
}
