// Differential test: FUN_005e9940 (0x005E9940, __thiscall(a1, a2), RET 8) against the original code: hash update(data a1, length a2): bit counter this+0x10 (low) / +0x14 (high), 64-byte block buffer this+0x18.
// Lengths 0..150 (short: the data only fills the buffer; long: the first block is completed, then whole 64-byte blocks are taken straight from the data in the loop, the tail is buffered), the fill level
// ((low>>3)&0x3F) random, the low counter near 0xFFFFFFFF in 1/4 of the runs to drive the carry into the high counter. The block compression 0x005E9A70 (RET 4, ECX = this; mocked at 0x005E999F / 0x005E99BC)
// logs its pointer argument (buffer or a data address: stable addresses). EAX = the byte count left in the last `rep movsb` setup (full EAX). The original's `rep movsd` / `rep movsb` copies are std::memcpy in the C++ version (disjoint blocks).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e9940.cpp"

LAB_TEST(0x005E9940, 183, FUN_005e9940) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, uint32_t);
    const Fn original = (Fn)0x005E9940;
    lab::CallMocks cm;
    cm.mock(0x005E9A70, (void*)&lab::MockU32<0x005E9A70, uint32_t>::fn);
    cm.sites({0x005E999F, 0x005E99BC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t data[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        if (i % 4 == 0) lab::put32(self, 0x10, 0xFFFFFF00u | c.rng.below(256));
        const uint32_t len = (i % 7 == 0) ? 0u : c.rng.below(151);
        const uint32_t off = c.rng.below(0x40);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, data + off, len); },
                  [&] { return h2::impl::FUN_005e9940(self, nullptr, (uint32_t)(uintptr_t)(data + off), len); });
    }
}
