// Differential test: ZSTDOBJ_vf052 (0x00455180) against the original code. The only call (0x004551A0, __thiscall, RET 4 = one stack arg) is mocked. The mock REWRITES this+0x14
// in about three out of four cases (bits 1..3 clear / one of them set / anything), so a reimplementation that read the field before the call (or kept a stale copy) is
// caught; in the other cases the random field value is used as it is. EAX is the value of this+0x14 after the call with bit 0 cleared on the store path (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSTDOBJ_vf052.cpp"

namespace {
uint32_t __fastcall ZSTDOBJ_vf052_Base(void* self, void*, uint32_t arg) {
    lab::rec(0x004551A0, self, arg);
    const uint32_t k = lab::ret32();
    switch (k & 3) {
        case 0: break;                                                                  // memory untouched
        case 1: lab::put32(self, 0x14, lab::ret32() & ~0xEu); break;                    // bits 1..3 clear: the store path
        case 2: lab::put32(self, 0x14, lab::ret32() | (2u << ((k >> 4) % 3))); break;   // exactly one of bits 1..3 forced on: the skip path
        default: lab::put32(self, 0x14, lab::ret32()); break;
    }
    return lab::ret32();
}
}

LAB_TEST(0x00455180, 30, ZSTDOBJ_vf052) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // RET 4
    const Fn original = (Fn)0x00455180;
    lab::CallMocks cm;
    cm.mock(0x004551A0, (void*)&ZSTDOBJ_vf052_Base);
    cm.sites({0x00455188});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t arg = c.rng.u32();
        switch (i & 7) {                                             // boundary values for the field the function tests (when the mock leaves it alone)
            case 0: lab::put32(obj, 0x14, 0); break;
            case 1: lab::put32(obj, 0x14, 1); break;
            case 2: lab::put32(obj, 0x14, 0xFFFFFFFFu); break;
            case 3: lab::put32(obj, 0x14, 0xFFFFFFF1u); break;       // bits 1..3 clear, everything else set
            case 4: lab::put32(obj, 0x14, 0x00000100u); break;       // bit 8 only: `test al, 0xe` must not see it
            case 5: lab::put32(obj, 0x14, 0x0000000Eu); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, arg); }, [&] { return h2::impl::ZSTDOBJ_vf052(obj, nullptr, arg); });
    }
}
