// Differential test: FUN_005b74f0 (0x005B74F0, __thiscall, four stack arguments, RET 0x10; 131 bytes) against the original.
// 0x005B7580 (site 0x005B74F5, __thiscall, RET 4: its own bytes; it reads ECX first) mocked: logs ECX and the name argument, returns 0 (1 case of 6: the -1
// exit) or the entry block E (0x400 bytes). [E+4] always negative (the non-negative path faults in the original, page 0: cov_waiver), bit 30 set or clear;
// [E+0x10] = 0..7 (header slot). Header flags [h+4] top bits 00 / 01 / 10 / 11 (all four), [h+8] = 0..0x40 (the data offset); offset 0..0x40;
// size 0..0x40 (every residue mod 4 and 0). dst = a separate 0x80-byte block (random; compared afterwards).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b74f0.cpp"

namespace {
typedef uint32_t(__thiscall* v5b7_Fn)(void*, uint32_t, void*, uint32_t, uint32_t);
uint8_t* v5b7_E;
uint32_t __fastcall v5b7_M(void* self, void*, uint32_t name) {
    lab::rec(0x005B7580, self, name);
    return (lab::ret32() % 6 == 0) ? 0u : (uint32_t)(uintptr_t)v5b7_E;
}
} // namespace

LAB_TEST(0x005B74F0, 131, FUN_005b74f0) {
    lab::CallMocks cm;
    cm.mock(0x005B7580, (void*)&v5b7_M);
    cm.sites({0x005B74F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], e[0x400], dst[0x80];
    v5b7_E = e;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(e, sizeof e);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, e, sizeof e);
        lab::fill(c.rng, dst, sizeof dst);
        const bool bit30 = c.rng.below(2) != 0;
        const uint32_t f = 0x80000000u | (bit30 ? 0x40000000u : 0u) | (c.rng.u32() & 0x3FFFFFFFu);
        lab::put32(e, 4, f);
        const uint32_t slot = c.rng.below(8);
        lab::put32(e, 0x10, slot);
        const uint32_t ho = bit30 ? 0x14u + slot * 4u : 0x10u;
        lab::put32(e, ho + 4, (c.rng.below(4) << 30) | (c.rng.u32() & 0x3FFFFFFFu));
        lab::put32(e, ho + 8, c.rng.below(0x41));
        const uint32_t name = c.rng.u32(), size = c.rng.below(0x41), off = c.rng.below(0x41);
        lab::Both(c, sc, c.rng.u32(), [&] { return ((v5b7_Fn)0x005B74F0)(self, name, dst, size, off); },
                  [&] { return h2::impl::FUN_005b74f0(self, nullptr, name, dst, size, off); });
    }
}
