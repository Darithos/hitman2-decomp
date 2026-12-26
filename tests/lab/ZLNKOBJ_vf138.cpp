// Differential test: ZLNKOBJ_vf138 (0x0047EBE0) against the original code. The direct callee 0x005B2020 (register convention ECX/EDX, plain RET) is mocked;
// its scripted result is zero about half of the time and an arbitrary non-zero 32-bit value otherwise (the original applies NEG / SBB / INC to the full EAX).
// The full EAX is compared on every path: flag bit clear, obj == 0xFFFFFFB4 (obj + 0x4C wraps to 0), and the matcher result 0 / non-zero.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf138.cpp"

namespace {

uint32_t __fastcall M5B2020(void* ecx, uint32_t edx) {
    lab::rec(0x005B2020, ecx, edx);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}

} // namespace

LAB_TEST(0x0047EBE0, 42, ZLNKOBJ_vf138) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047EBE0;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.sites({0x0047EBF7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t rec[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::putp(self, 0x1C, rec);
        rec[4] = (uint8_t)((rec[4] & 0xFE) | (c.rng.below(4) != 0 ? 1 : 0));          // flag bit 0 set 3 times out of 4
        switch (c.rng.below(5)) {                                                      // the object field: wrap case, null, or arbitrary
            case 0: lab::put32(rec, 0x14, 0xFFFFFFB4u); break;
            case 1: lab::put32(rec, 0x14, 0u); break;
            default: break;
        }
        const uint32_t name = c.rng.u32(), unusedArg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, unusedArg); }, [&] { return h2::impl::ZLNKOBJ_vf138(self, nullptr, name, unusedArg); });
    }
}
