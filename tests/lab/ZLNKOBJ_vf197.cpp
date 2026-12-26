// Differential test: ZLNKOBJ_vf197 (0x0047F5E0) against the original code. The direct call 0x00613880 (__thiscall, 1 stack dword) and the virtual slot 170 are mocked: the
// call mock logs ECX (= the dword at this+0x6C) and its argument; slot 170 returns a pointer into a table of 0x30-byte records full of special floats. The float result
// is left in ST0 (compared within the lab's float tolerance); the table / object must stay untouched. Includes indexes whose *0x30 wraps around 2^32.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf197.cpp"

namespace {
alignas(16) uint8_t g_table[0x30 * 12];
void* __fastcall Slot170(void* self, void*) {            // no stack arguments; returns the base of the record table (record #5 of g_table)
    lab::rec(170, self);
    return g_table + 0x30 * 5;
}
}

LAB_TEST(0x0047F5E0, 49, ZLNKOBJ_vf197) {
    typedef float(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x0047F5E0;
    lab::MockVT vt;
    vt.set(170, (void*)&Slot170);
    lab::CallMocks cm;
    cm.mock(0x00613880, (void*)&lab::MockU32<0x00613880, uint32_t>::fn);          // __thiscall, 1 stack arg
    cm.sites({0x0047F5E7});                                                        // the `call 0x00613880` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_table, sizeof g_table);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        for (size_t off = 0; off + 4 <= sizeof g_table; off += 4) {                // a mix of ordinary floats and special values; no signalling NaNs (a chain of three operands)
            const bool plain = c.rng.below(4) != 0;
            lab::put32(g_table, off, plain ? lab::u32Of(c.rng.f(-50.0f, 50.0f)) : lab::specialF32q(c.rng));
        }
        int32_t index;
        switch (c.rng.below(6)) {
            case 0: index = (int32_t)c.rng.below(7) - 5;  break;                   // -5 .. 1
            case 1: index = (int32_t)c.rng.below(6);      break;                   // 0 .. 5  (records 5 .. 10)
            case 2: index = 89478485 + (int32_t)c.rng.below(6); break;            // 89478485 * 0x30 = 2^32 - 16: the product wraps to (0x30 * n) - 16
            case 3: index = -89478485 - (int32_t)c.rng.below(3); break;           // wraps the other way (+16 bytes)
            default: index = (int32_t)c.rng.below(6) - 1; break;
        }
        // keep the effective address inside g_table: the record base is record 5, plus index*0x30 (mod 2^32) plus the 0x10..0x1B field offsets
        const uint32_t effOff = 0x30u * 5u + (uint32_t)index * 0x30u;
        if (effOff + 0x1Cu > sizeof g_table) { --i; continue; }               // (a wrapped-negative offset is huge as unsigned and is skipped too)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index); }, [&] { return h2::impl::ZLNKOBJ_vf197(self, nullptr, index); });
    }
}
