// Differential test: FUN_004cc990 (0x004CC990, constructor of the doors.cpp event base, vtable 0x00652C74) against the original code.
// The one callee 0x005ADE50 (__thiscall, RET 8, two stack arguments (2, 0), ECX = this+4) is mocked: the log records ECX and both arguments, so a wrong receiver or a swapped
// argument order shows. The vtable store and EAX = this (full 32 bits) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cc990.cpp"

LAB_TEST(0x004CC990, 25, FUN_004cc990) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004CC990;
    lab::CallMocks cm;
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x004CC99A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004cc990(self, nullptr); });
    }
}
