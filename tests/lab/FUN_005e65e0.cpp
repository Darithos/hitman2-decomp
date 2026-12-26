// Differential test: FUN_005e65e0 (0x005E65E0) against the original code (__thiscall, one argument `key`, RET 4):
//   r = 0x005E9160(ECX = [this+0x84], key, [this+0x12]) ; if (r == -1) return 0xFFFFFF00 ; v = 0x005E7880(ECX = this, r) ; [this+0x94] = v ; return (v & 0xFFFFFF00) | 1
// 0x005E9160 (__thiscall, two stack arguments, RET 8) returns -1 about a third of the time, else a random value; 0x005E7880 (__thiscall, one argument, RET 4) returns a random full value.
// Both write EAX on every path, so plain mocks are right (see the header). Full EAX and the stored dword (+0x94) compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e65e0.cpp"

namespace {
uint32_t __fastcall M5E9160(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005E9160, self, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0xFFFFFFFFu : (lab::ret32() | (r & 4 ? 0u : 0x80000000u));
}
}

LAB_TEST(0x005E65E0, 54, FUN_005e65e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E65E0;
    lab::CallMocks cm;
    cm.mock(0x005E9160, (void*)&M5E9160);
    cm.mock(0x005E7880, (void*)&lab::MockU32<0x005E7880, uint32_t>::fn);
    cm.sites({0x005E65F2, 0x005E6605});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005e65e0(self, nullptr, key); });
    }
}
